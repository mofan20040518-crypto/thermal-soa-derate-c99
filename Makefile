CC ?= gcc
CFLAGS ?= -O2 -std=c99 -Wall -Wextra -Werror -Iinclude
LDFLAGS ?= -lm

all: test

test:
	$(CC) $(CFLAGS) src/thermal_soa.c tests/test_thermal_soa.c -o test_thermal_soa $(LDFLAGS)
	./test_thermal_soa

clean:
	rm -f test_thermal_soa test_thermal_soa.exe
