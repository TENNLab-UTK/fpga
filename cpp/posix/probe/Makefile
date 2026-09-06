# Copyright (c) 2026 Simon D. Levy
#
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

SRC = ../../src

all: probe

probe: main.cpp ../newserial.cpp $(SRC)/*.h*
	g++ -Wall -I$(SRC) -o probe main.cpp

run: probe
	./probe

edit:
	vim main.cpp

clean:
	rm -rf probe
