PROGS := vtprocess vtsetwait

all: $(PROGS)

%: %.c Makefile
	$(CC) -static -o $@ $<
