CC=gcc
SRC=src/main
DEPS=src/include/std
BUILD=build

$(BUILD)/pilot: $(SRC)/*.c $(DEPS)/*.h $(BUILD)
	$(CC) -o $@ $(SRC)/*.c -lpcap -I $(DEPS) -g
clean:
	rm -rf $(BUILD)
$(BUILD):
	if [ ! -d $@ ]; then	\
		mkdir $@;	\
	fi
