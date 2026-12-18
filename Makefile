CC      = gcc
CFLAGS  = -Wall -Wextra -g
LDLIBS  = -lm
BUILD   = build

# Compilation stages use -O0 and no -g so the output stays readable.
STAGE_FLAGS = -Wall -Wextra -O0
NAME        = $(basename $(notdir $(FILE)))
SRC         = $(abspath $(FILE))
OUT         = $(BUILD)/$(NAME)
LINES      ?= 40

define require_file
	@test -n "$(FILE)" || { echo "Usage: make $@ FILE=path/to/file.c"; exit 1; }
	@mkdir -p $(OUT)
endef

.PHONY: run clean stages preprocess asm object disasm hex exe

# Usage: make run FILE=path/to/file.c [ARGS="arg1 arg2"]
run:
	@test -n "$(FILE)" || { echo "Usage: make run FILE=path/to/file.c [ARGS=\"...\"]"; exit 1; }
	@mkdir -p $(BUILD)/bin
	@$(CC) $(CFLAGS) $(SRC) -o $(BUILD)/bin/$(NAME) $(LDLIBS)
	@# Run from the file's directory so relative paths (e.g. file.txt) work.
	@cd $(dir $(SRC)) && $(abspath $(BUILD))/bin/$(NAME) $(ARGS)

# Stage 1: preprocessing (#include expanded, macros replaced) -> .i
preprocess:
	$(require_file)
	$(CC) -E $(SRC) -o $(OUT)/$(NAME).i
	@echo "== Preprocessed C (last $(LINES) lines of $(OUT)/$(NAME).i) =="
	@tail -n $(LINES) $(OUT)/$(NAME).i

# Stage 2: compilation to assembly -> .s
asm:
	$(require_file)
	$(CC) $(STAGE_FLAGS) -S $(SRC) -o $(OUT)/$(NAME).s
	@echo "== Assembly ($(OUT)/$(NAME).s) =="
	@head -n $(LINES) $(OUT)/$(NAME).s

# Stage 3: assembling to machine code (relocatable object file) -> .o
object:
	$(require_file)
	$(CC) $(STAGE_FLAGS) -c $(SRC) -o $(OUT)/$(NAME).o
	@file $(OUT)/$(NAME).o
	@size $(OUT)/$(NAME).o

# Machine code bytes next to the instructions they encode
disasm: object
	@echo "== Disassembly: address, machine code bytes, instruction =="
	@objdump -d $(OUT)/$(NAME).o | head -n $(LINES)

# Raw bytes of the object file
hex: object
	@echo "== Raw bytes of $(OUT)/$(NAME).o =="
	@xxd $(OUT)/$(NAME).o | head -n $(LINES)

# Stage 4: linking -> executable
exe: object
	$(CC) $(OUT)/$(NAME).o -o $(OUT)/$(NAME) $(LDLIBS)
	@file $(OUT)/$(NAME)
	@echo "== Symbols in the object file (U = undefined, resolved by the linker) =="
	@nm $(OUT)/$(NAME).o
	@echo "== Linked libraries =="
	@otool -L $(OUT)/$(NAME) 2>/dev/null || ldd $(OUT)/$(NAME)

# All stages in order. Full outputs are saved under build/<name>/.
stages:
	@test -n "$(FILE)" || { echo "Usage: make stages FILE=path/to/file.c [LINES=40]"; exit 1; }
	@echo "\n######## 0. SOURCE ($(FILE)) ########"
	@head -n $(LINES) $(SRC)
	@echo "\n######## 1. PREPROCESS ########"
	@$(MAKE) --no-print-directory preprocess FILE=$(FILE) LINES=$(LINES)
	@echo "\n######## 2. COMPILE TO ASSEMBLY ########"
	@$(MAKE) --no-print-directory asm FILE=$(FILE) LINES=$(LINES)
	@echo "\n######## 3. ASSEMBLE TO MACHINE CODE ########"
	@$(MAKE) --no-print-directory disasm FILE=$(FILE) LINES=$(LINES)
	@$(MAKE) --no-print-directory hex FILE=$(FILE) LINES=10
	@echo "\n######## 4. LINK TO EXECUTABLE ########"
	@$(MAKE) --no-print-directory exe FILE=$(FILE)
	@echo "\nAll outputs saved in $(OUT)/"

clean:
	rm -rf $(BUILD)
