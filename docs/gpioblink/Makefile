# Makefile

# EXECUTABLE=gpioevent
#EXECUTABLE=gpiochip
#EXECUTABLE=gpiochip-v2
#EXECUTABLE=gpiochip-lib
#EXECUTABLE=servo
EXECUTABLE=gpioblink

SOURCES=$(EXECUTABLE).c

OBJECTS=$(SOURCES:.c=.o)

# LDFLAGS += -lgpiod
CFLAGS += -g3 -Wall -O0

# CC=$(CROSS_COMPILE)gcc

.cpp.o:
	$(CC) $(CFLAGS) $< -o $@

all: $(SOURCES) $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(LDFLAGS) $^ -o $@

clean:
	$(RM) $(EXECUTABLE) *.o

install: $(EXECUTABLE)
	mkdir -p $(DESTDIR)/$(BINDIR)
	install -m 0755 $< $(DESTDIR)/$(BINDIR)

copy:
	scp $(EXECUTABLE) root@192.168.7.2:
	#scp $(EXECUTABLE) root@10.0.0.100:

