DAYS := $(wildcard day*)

.PHONY: all clean $(DAYS)
all: $(DAYS)

$(DAYS):
	$(CC) -O2 -o $@/solution.bin $@/solution.c $(LDLIBS)
	cd $@ && ./solution.bin
	cd $@ && hyperfine -N --warmup 100 ./solution.bin

clean:
	rm -f day*/solution.bin
