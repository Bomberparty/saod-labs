lab_1:
	gcc -o 1 src/examples/saod_lab_1/*.c
lab_2:
	gcc -o 2 src/examples/saod_lab_2/*.c
lab_3:
	gcc -o 3 src/examples/saod_lab_3/*.c
lab_4:
	gcc -o 4 src/examples/saod_lab_4/*.c
lab_5:
	gcc -o 5 src/examples/saod_lab_5/*.c
lab_6:
	gcc -o 6 src/examples/saod_lab_6/main.c
lab_7:
	gcc -o 7 src/examples/saod_lab_7/main.c
lab_8:
	gcc -o 8 src/examples/saod_lab_8/main.c
lab_9:
	gcc -o 9 src/examples/saod_lab_9/main.c
lab_10:
	gcc -o 10 src/examples/saod_lab_10/main.c
lab_11:
	gcc -o 11 src/examples/saod_lab_11/*.c
lab_12:
	gcc -o 12 src/examples/saod_lab_12/main.c
# lab_13:
# 	gcc -o 13 src/examples/saod_lab_13/main.c
# lab_14:
# 	gcc -o 14 src/examples/saod_lab_13/main.c
lab_15:
	gcc -o 15 src/examples/saod_lab_15/main.c
lab_16:
	gcc -o 16 src/examples/saod_lab_16/main.c
lab_17:
	gcc -o 17 src/examples/saod_lab_17/main.c -lm
lab_18:
	gcc -o 18 src/examples/saod_lab_18/*.c

all:
	gcc -o 6 src/examples/saod_lab_6/main.c
	gcc -o 7 src/examples/saod_lab_7/main.c
	gcc -o 8 src/examples/saod_lab_8/main.c
	gcc -o 9 src/examples/saod_lab_9/main.c
	gcc -o 10 src/examples/saod_lab_10/main.c
	gcc -o 11 src/examples/saod_lab_11/*.c
	gcc -o 12 src/examples/saod_lab_12/main.c
# gcc -o 13 src/examples/saod_lab_13/main.c
# gcc -o 14 src/examples/saod_lab_14/main.c
	gcc -o 15 src/examples/saod_lab_15/main.c
	gcc -o 16 src/examples/saod_lab_16/main.c
	gcc -o 17 src/examples/saod_lab_17/main.c -lm
	gcc -o 18 src/examples/saod_lab_18/*.c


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


