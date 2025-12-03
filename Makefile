CFLAGS += $(shell pkg-config --cflags libgpiod )
LDLIBS += $(shell pkg-config --libs libgpiod )

PROG := esme-gpio-toggle
OBJS := esme-gpio-toggle.o

all: $(PROG)

$(PROG): $(OBJS)

clean:
	rm -f $(OBJS) $(PROG)

install: $(PROG)
	install -d $(DESTDIR)/usr/bin
	install -m 0755 -o root -g root $(PROG) $(DESTDIR)/usr/bin/