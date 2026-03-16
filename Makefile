SOURCE := $(wildcard *.c)
OBJECTS := $(SOURCE:.c=.o)

CFLAGS := -g

CPPFLAGS := -Iinclude

LDFLAGS := -lm

libalg.a: $(OBJECTS)
	$(AR) -rcs $@ $^

simplify: examples/simplify.c libalg.a
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

.PHONY: clean

clean:
	rm -rf $(OBJECTS) simplify libalg.a
