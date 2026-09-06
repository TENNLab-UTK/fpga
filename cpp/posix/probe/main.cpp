#include "serial.hpp"

static void do_read(Serial & proc)
{
    const auto avail = proc.Available();
    for (size_t i=0; i<avail; ++i) {
        printf("read:  0x%02X\n", proc.Read(i));
    }
}

int main()
{
    Serial serial;

    serial.Begin("/dev/ttyUSB1");

    serial.Write(0xc0);
    do_read(serial);
    serial.Write(0xc0);
    do_read(serial);
    serial.Write(0x03);
    serial.Write(0x80);
    do_read(serial);

    printf("\n");

    serial.Write(0xc0);
    do_read(serial);
    serial.Write(0x68);
    serial.Write(0x03);
    serial.Write(0x80);
    do_read(serial);

    printf("\n");

    serial.Write(0xc0);
    do_read(serial);
    serial.Write(0x48);
    serial.Write(0x03);
    serial.Write(0x80);
    do_read(serial);

    printf("\n");

    serial.Write(0xc0);
    do_read(serial);
    serial.Write(0x48);
    serial.Write(0x68);
    serial.Write(0x03);
    serial.Write(0x80);
    do_read(serial);

    serial.Close();

    return 0;
}
