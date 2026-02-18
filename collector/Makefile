CC     = gcc
CFLAGS = -Wall -Wextra -O2 -fPIC

all: libmetrics.dylib

# Su macOS la libreria condivisa ha estensione .dylib
libmetrics.dylib: metrics.c metrics.h
	$(CC) $(CFLAGS) -dynamiclib -o $@ metrics.c \
		-framework CoreFoundation

test: metrics.c metrics.h
	$(CC) $(CFLAGS) -DTEST_MAIN metrics.c -o test_metrics \
		-framework CoreFoundation

clean:
	rm -f *.o *.dylib test_metrics