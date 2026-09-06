/*
 * Copyright (c) 2026 Simon D. Levy
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#pragma once

#include <stdint.h>
#include <string>

#include <fpga_client.h>

namespace neuro {

    class Serial {

        public:

            static uint8_t Available();

            static void Begin(const std::string port);

            static void Close();

            static uint8_t Read(uint8_t index);

            static void Write(const uint8_t byte);
    }; 

}
