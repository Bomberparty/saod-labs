all: lab_1 lab_2 lab_3 lab_4 lab_5 lab_6 lab_7 lab_8 lab_9 lab_10 lab_11 lab_12 lab_15 lab_16 lab_17 lab_18 lab_19 lab_20
	$(lab_1)
	$(lab_2)
	$(lab_3)
	$(lab_4)
	$(lab_5)
	$(lab_6)
	$(lab_7)
	$(lab_8)
	$(lab_9)
	$(lab_10)
	$(lab_11)
	$(lab_12)
# $(lab_13)
# $(lab_14)
	$(lab_15)
	$(lab_16)
	$(lab_17)
	$(lab_18)
	$(lab_19)
	$(lab_20)

lab_1: $(wildcard src/examples/saod_lab_1/*.c)
	gcc -o 1 $(wildcard src/examples/saod_lab_1/*.c)
lab_2: $(wildcard src/examples/saod_lab_2/*.c)
	gcc -o 2 $(wildcard src/examples/saod_lab_2/*.c)
lab_3: $(wildcard src/examples/saod_lab_3/*.c)
	gcc -o 3 $(wildcard src/examples/saod_lab_3/*.c)
lab_4: $(wildcard src/examples/saod_lab_4/*.c)
	gcc -o 4 $(wildcard src/examples/saod_lab_4/*.c)
lab_5: $(wildcard src/examples/saod_lab_5/*.c)
	gcc -o 5 $(wildcard src/examples/saod_lab_5/*.c)
lab_6: src/examples/saod_lab_6/main.c
	gcc -o 6 src/examples/saod_lab_6/main.c
lab_7: src/examples/saod_lab_7/main.c
	gcc -o 7 src/examples/saod_lab_7/main.c
lab_8: src/examples/saod_lab_8/main.c
	gcc -o 8 src/examples/saod_lab_8/main.c
lab_9: src/examples/saod_lab_9/main.c
	gcc -o 9 src/examples/saod_lab_9/main.c
lab_10: src/examples/saod_lab_10/main.c
	gcc -o 10 src/examples/saod_lab_10/main.c
lab_11: $(wildcard src/examples/saod_lab_11/*.c)
	gcc -o 11 $(wildcard src/examples/saod_lab_11/*.c)
lab_12: src/examples/saod_lab_12/main.c
	gcc -o 12 src/examples/saod_lab_12/main.c
# lab_13:
# 	gcc -o 13 src/examples/saod_lab_13/main.c
# lab_14:
# 	gcc -o 14 src/examples/saod_lab_13/main.c
lab_15: src/examples/saod_lab_15/main.c
	gcc -o 15 src/examples/saod_lab_15/main.c
lab_16: src/examples/saod_lab_16/main.c
	gcc -o 16 src/examples/saod_lab_16/main.c -lm
lab_17: src/examples/saod_lab_17/main.c
	gcc -o 17 src/examples/saod_lab_17/main.c -lm
lab_18: $(wildcard src/examples/saod_lab_18/*.c)
	gcc -o 18 $(wildcard src/examples/saod_lab_18/*.c)
lab_19: $(wildcard src/examples/saod_lab_19/*.c)
	gcc -o 19 $(wildcard src/examples/saod_lab_19/*.c)
lab_20: $(wildcard src/examples/saod_lab_20/*.c)
	gcc -o 20 $(wildcard src/examples/saod_lab_20/*.c)

install:
	sudo cp 6 /usr/bin/
	sudo cp 7 /usr/bin/
	sudo cp 8 /usr/bin/
	sudo cp 9 /usr/bin/
	sudo cp 10 /usr/bin/
	sudo cp 11 /usr/bin/
	sudo cp 12 /usr/bin/
# sudo cp 13 /usr/bin/
# sudo cp 14 /usr/bin/
	sudo cp 15 /usr/bin/
	sudo cp 16 /usr/bin/
	sudo cp 17w /usr/bin/


