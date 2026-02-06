.PHONY: all task1 task2 task3 task4 clean

all: task1 task2 task3 task4

################################################################
# Task 1 
################################################################

hello: hello.c
	@gcc -Wall -Wextra -Werror -o hello hello.c
	@gcc -Wall -Wextra -Werror -c hello.c

task1: hello
	@echo "----- Task 1 Запуск hello -----"
	@./hello
	@echo "----- Вывод nm hello -----"
	@nm hello
	@echo "----- Вывод ldd hello -----"
	@ldd hello

################################################################
# Task 2 Статическая библиотека
################################################################

hello_from_static_lib.o: hello_from_static_lib.c
	@gcc -Wall -Wextra -Werror -c hello_from_static_lib.c

libhello_static.a: hello_from_static_lib.o
	@ar rcs libhello_static.a hello_from_static_lib.o
	
hello_static: hello_static.c libhello_static.a
	
	@gcc -Wall -Wextra -Werror -o hello_static hello_static.c libhello_static.a

task2: libhello_static.a hello_static
	@nm  hello_from_static_lib.o
	@echo "----- Task 2 Запуск hello_static (статическая библиотека) -----"
	@./hello_static
	@echo "----- Вывод nm hello_static -----"
	@nm hello_static


	

################################################################
# Task 3 Динамическая библиотека линковка во время компиляции
################################################################

hello_from_dynamic_lib.o: hello_from_dynamic_lib.c
	@gcc -Wall -Wextra -Werror -fPIC -c hello_from_dynamic_lib.c

libhello_dynamic.so: hello_from_dynamic_lib.o
	@gcc -shared -o libhello_dynamic.so hello_from_dynamic_lib.o

hello_dynamic: hello_dynamic.c libhello_dynamic.so
	@gcc -Wall -Wextra -Werror -o hello_dynamic hello_dynamic.c -L. -lhello_dynamic -Wl,-rpath=.

task3: libhello_dynamic.so hello_dynamic
	@echo "----- Task 3 Запуск hello_dynamic (динамическая библиотека) -----"
	@./hello_dynamic
	@echo "----- Вывод nm hello_dynamic -----"
	@nm hello_dynamic
	@echo "----- Вывод ldd hello_dynamic -----"
	@ldd hello_dynamic

################################################################
# Task 4 динамическая библиотека  во время выполнения dlopen
################################################################

hello_from_dyn_runtime_lib.o: hello_from_dyn_runtime_lib.c
	@gcc -Wall -Wextra -Werror -fPIC -c hello_from_dyn_runtime_lib.c

libhello_runtime.so: hello_from_dyn_runtime_lib.o
	@gcc -shared -o libhello_runtime.so hello_from_dyn_runtime_lib.o

hello_dlopen: hello_dlopen.c libhello_runtime.so
	@gcc -O0 -Wall -Wextra -Werror -o hello_dlopen hello_dlopen.c -ldl

task4: libhello_runtime.so hello_dlopen
	@echo "----- Task 4 Запуск hello_dlopen (динамическая загрузка через dlopen) -----"
	@./hello_dlopen
	@echo "----- Вывод ldd hello_dlopen -----"
	@ldd hello_dlopen

################################################################
# Очистка
################################################################

clean:
	@rm -f hello hello_static hello_dynamic hello_dlopen *.o *.a *.so
	@echo "Очищено."

showelf1:
	@echo "просмтор elf  файла hello_static"
	@readelf -a -W hello_s1atic 