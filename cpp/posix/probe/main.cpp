#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#include <string>

static const char * kUsbPort = "/dev/ttyUSB1";
static const speed_t kBaudRate = B4000000;
static const uint32_t kDefaultTimeoutMsec = 20;
static const size_t kMaxMessageSize = 4096;

/*
static int open_uart(const char * path, speed_t speed)
{
    int fd = open(path, O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (fd < 0) {
        fprintf(stderr, "open %s: %s\n", path, strerror(errno));
        exit(1);
    }

    struct termios tio;
    if (tcgetattr(fd, &tio) != 0) {
        perror("tcgetattr");
        close(fd);
        exit(1);
    }

    cfmakeraw(&tio);
    tio.c_cflag &= ~(CSIZE | CSTOPB | PARENB | CRTSCTS);
    tio.c_cflag |= CS8 | CLOCAL | CREAD;
    tio.c_cc[VMIN] = 0;  // poll() does the waiting
    tio.c_cc[VTIME] = 0;

    if (cfsetispeed(&tio, speed) != 0 || cfsetospeed(&tio, speed) != 0) {
        perror("cfsetspeed");
        close(fd);
        exit(1);
    }
    if (tcsetattr(fd, TCSANOW, &tio) != 0) {
        perror("tcsetattr");
        close(fd);
        exit(1);
    }

    tcflush(fd, TCIOFLUSH);
    return fd;
}

static void try_read(const int fd)
{
    uint8_t buf[kMaxMessageSize] = {};

    size_t got = 0;

    // Read until the line has been quiet for kDefaultTimeoutMsec, or buf is full
    while (got < kMaxMessageSize) {

        struct pollfd pfd = { .fd = fd, .events = POLLIN, .revents = 0 };

        int r = poll(&pfd, 1, kDefaultTimeoutMsec);
        if (r < 0) {
            if (errno == EINTR)
                continue;
            perror("poll");
            exit(1);
        }
        if (r == 0)
            break;

        size_t n = read(fd, buf + got, kMaxMessageSize - got);
        if (n < 0) {
            if (errno == EINTR || errno == EAGAIN)
                continue;
            perror("read");
            exit(1);
        }
        if (n == 0)
            break;

        got += (size_t)n;
    }

    for (size_t i=0; i<got; ++i) {
        printf("read:  0x%02X\n", buf[i]);
    }
}

static void _write(const int fd, const uint8_t byte)
{
    printf("write: 0x%02X\n", byte);
    write(fd, &byte, 1);
}
*/

class Processor {

    private:

        static const size_t kMaxMessageSize = 4096;

    public:

        Processor(const std::string port, const speed_t baud,
                const bool debug=false)
            : port_(port), baud_(baud), debug_(debug) {}

        void Begin()
        {
            const auto path = port_.c_str();
            fd_ = open(path, O_RDWR | O_NOCTTY | O_NONBLOCK);
            if (fd_ < 0) {
                fprintf(stderr, "open %s: %s\n", path, strerror(errno));
                exit(1);
            }

            struct termios tio;
            if (tcgetattr(fd_, &tio) != 0) {
                perror("tcgetattr");
                close(fd_);
                exit(1);
            }

            cfmakeraw(&tio);
            tio.c_cflag &= ~(CSIZE | CSTOPB | PARENB | CRTSCTS);
            tio.c_cflag |= CS8 | CLOCAL | CREAD;
            tio.c_cc[VMIN] = 0;  /* poll() does the waiting */
            tio.c_cc[VTIME] = 0;

            if (cfsetispeed(&tio, baud_) != 0 || cfsetospeed(&tio, baud_) != 0) {
                perror("cfsetspeed");
                close(fd_);
                exit(1);
            }
            if (tcsetattr(fd_, TCSANOW, &tio) != 0) {
                perror("tcsetattr");
                close(fd_);
                exit(1);
            }

            tcflush(fd_, TCIOFLUSH);
        }

        void Write(const uint8_t byte)
        {
            if (debug_) {
                printf("write: 0x%02X\n", byte);
            }
            write(fd_, &byte, 1);
        }

        uint8_t Available()
        {
            size_t got = 0;

            // Read until the line has been quiet for kDefaultTimeoutMsec, or buf is full
            while (got < kMaxMessageSize) {

                struct pollfd pfd = { .fd = fd_, .events = POLLIN, .revents = 0 };

                int r = poll(&pfd, 1, kDefaultTimeoutMsec);
                if (r < 0) {
                    if (errno == EINTR)
                        continue;
                    perror("poll");
                    exit(1);
                }
                if (r == 0)
                    break;

                size_t n = read(fd_, buf_ + got, kMaxMessageSize - got);
                if (n < 0) {
                    if (errno == EINTR || errno == EAGAIN)
                        continue;
                    perror("read");
                    exit(1);
                }
                if (n == 0)
                    break;

                got += (size_t)n;
            }

            return got;
        }

        uint8_t Read(uint8_t index)
        {
            return buf_[index];
        }

        void Close()
        {
            close(fd_);
        }

    private:

        std::string port_;
        speed_t baud_;
        bool debug_;

        int fd_;
        uint8_t buf_[kMaxMessageSize] = {};
};

static void do_read(Processor & proc)
{
    const auto avail = proc.Available();
    for (size_t i=0; i<avail; ++i) {
        printf("read:  0x%02X\n", proc.Read(i));
    }
}

int main()
{
    auto proc = Processor(kUsbPort, kBaudRate, true);

    proc.Begin();

    proc.Write(0xc0);
    do_read(proc);
    proc.Write(0xc0);
    do_read(proc);
    proc.Write(0x03);
    proc.Write(0x80);
    do_read(proc);

    proc.Close();

    /*
    const auto fd = open_uart(kUsbPort, kBaudRate);

    _write(fd, 0xc0);
    try_read(fd);
    _write(fd, 0xc0);
    try_read(fd);
    _write(fd, 0x03);
    _write(fd, 0x80);
    try_read(fd);

    printf("\n");

    _write(fd, 0xc0);
    try_read(fd);
    _write(fd, 0x68);
    _write(fd, 0x03);
    _write(fd, 0x80);
    try_read(fd);

    printf("\n");

    _write(fd, 0xc0);
    try_read(fd);
    _write(fd, 0x48);
    _write(fd, 0x03);
    _write(fd, 0x80);
    try_read(fd);

    printf("\n");

    _write(fd, 0xc0);
    try_read(fd);
    _write(fd, 0x48);
    _write(fd, 0x68);
    _write(fd, 0x03);
    _write(fd, 0x80);
    try_read(fd);

    close(fd);
    */

    return 0;
}
