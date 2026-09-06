/*
 * Copyright (c) 2026 Simon D. Levy
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <stdio.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include <processor.hpp>
#include <posix/usb_serial.hpp>

static const std::string kPortName = "/dev/ttyUSB1";

static constexpr int kNumInputs = 2;
static constexpr int kNumOutputs = 1;
static constexpr int kChargeWidth = 0;
static constexpr int kEntryValueFactor = 1;
static constexpr bool kDebug = false;

static void run(neuro::Processor & proc, const bool a, const bool b)
{
    proc.ClearActivity();

    if (a) {
        proc.ApplySpike(0, 0, 1);
    }

    if (b) {
        proc.ApplySpike(1, 0, 1);
    }

    proc.Run(3);

    printf("input = %d,%d; output = %d\n", a, b, proc.GetOutputCount(0));

}

int main()
{
    auto ser = neuro::UsbSerial(kPortName);

    ser.Begin();

    auto proc = neuro::Processor(
            &ser,
            kNumInputs,
            kNumOutputs,
            kChargeWidth,
            kEntryValueFactor,
            kDebug);

    /*
    printf("A\n");

    proc.Sync();

    printf("B\n");*/

    run(proc, 0, 0);
    //run(proc, 0, 1);
    //run(proc, 1, 0);
    //run(proc, 1, 1);

    if (kDebug) {
        printf("\n");
    }

    return 0;
}
