.SILENT:

clean:
	rm ./tree

build:
	gcc ./main.c -o tree -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

run: build
	./tree