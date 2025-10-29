GCC = gcc
FLAGS =

PROGRAMAS = lab01 lab02 lab03 lab04 lab05 lab06 lab07 lab08 lab09

lab01:
	$(GCC) $(FLAGS) $@.c -o $@

lab02:
	$(GCC) $(FLAGS) $@.c -o $@

lab03:
	$(GCC) $(FLAGS) $@.c -o $@

lab04:
	$(GCC) $(FLAGS) $@.c -o $@

lab05:
	$(GCC) $(FLAGS) $@.c -o $@

lab06:
	$(GCC) $(FLAGS) $@.c -o $@

lab07:
	$(GCC) $(FLAGS) $@.c -o $@

lab08:
	$(GCC) $(FLAGS) $@.c -o $@

lab09:
	$(GCC) $(FLAGS) $@.c -o $@

clean:
	rm -f $(PROGRAMAS)

	
