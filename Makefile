build:
	gcc -o tema1 main.c queue.c sentinel_list.c train.c queue.h sentinel_list.h train.h
run:
	./tema1
clean:
	rm tema1