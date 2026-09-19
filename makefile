all : build test

build:
	
	-rm -rf compiler_build
	
	
	mkdir compiler_build
	cd compiler; \
		antlr4 -Dlanguage=Cpp -o generated/ teleidoscope_rules.g4 -visitor -no-listener; \
	cp -r ../lib/_deps .; \
	cmake -S . -B ../compiler_build; \
	cmake --build ../compiler_build
	

	cd compiler_build;\
	gcc -c ../compiler/runtime/runtime.c -o runtime.o;
	
	
SHELL := /bin/bash
test:
	@while read -r file <&3; do \
		filename=$$(basename "$$file"); \
		basename_no_ext=$$(basename "$$file" .tp); \
		printf "\n\033[1;34m--- $$filename ---\n\033[0m"; \
		printf "\033[1;34m"; cat "$$file"; printf "\033[0m\n"; \
		printf "\033[1;34m---------------------------------------\n\033[0m"; \
		./compiler_build/Teleidoscope "$$file" 2> >(sed "s/.*/\x1b[1;31m&\x1b[0m/"); wait $$! 2>/dev/null; \
		if [ ! -f "tests/$$basename_no_ext.o" ]; then \
			continue; \
		fi; \
		gcc "tests/$$basename_no_ext.o" compiler_build/runtime.o -o my_program 2> >(sed "s/.*/\x1b[1;32m&\x1b[0m/"); wait $$! 2>/dev/null; \
		printf "\033[1;33m"; \
		if [ ! -f "my_program" ]; then \
			continue; \
		fi; \
		./my_program 2>&1 < /dev/tty; \
		printf "\033[0m\n"; \
		rm -f "tests/$$basename_no_ext.o" my_program; \
	done 3< <(find tests -type f -name "*.tp")
	
.PHONY: all build test
	
