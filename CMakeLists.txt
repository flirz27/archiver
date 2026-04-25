cmake_minimum_required(VERSION 3.5.1)
project(archiver C)

set(SRC src/main.c
        src/buffer.c
        src/tree.c
        src/list.c
        src/huffman.c
        src/buffer.c
        src/buffer.c)

add_executable(${PROJECT_NAME} ${SRC}
        src/buffer.c)
