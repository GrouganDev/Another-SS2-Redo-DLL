# Builds the three files to copy into the game folder, in the game's own layout:
#   out/Bin/<YOUR DLL NAME>.dll      the mod (Win32 DLL, no CRT, no Windows SDK)
#
# Requirements: GNU make, clang, lld-link, llvm-dlltool and llvm-objdump (known to work with LLVM 21
# and 23).
# Nothing from the game is needed: the mod looks up the game's functions when the game loads it.

CLANG   ?= clang
LLD     ?= lld-link
DLLTOOL ?= llvm-dlltool
OBJDUMP ?= llvm-objdump

OUT := out
OBJ := $(OUT)/obj

# Change the name of your module file HERE
DLL := $(OUT)/Bin/ASS2R.dll

SRCS := $(wildcard src/*.cpp)
HDRS := $(wildcard src/*.h)
OBJS := $(SRCS:src/%.cpp=$(OBJ)/%.obj)
LIBS := $(OBJ)/kernel32.lib $(OBJ)/user32.lib $(OBJ)/msvcr71.lib

# -mno-stack-arg-probe: there is no CRT, hence no __chkstk (see the check after linking).
CXXFLAGS := --target=i686-pc-windows-msvc -O2 -msse2 -ffreestanding -fms-extensions \
            -fno-exceptions -fno-rtti -fno-stack-protector -fno-builtin -mno-stack-arg-probe \
            -Wall -Wno-unused-function -Wno-missing-braces
LDFLAGS  := /dll /nodefaultlib /noimplib /entry:_DllMainCRTStartup /subsystem:windows,5.01 \
            /safeseh:no

.PHONY: all clean
.DELETE_ON_ERROR:

all: $(DLL)

$(OBJ)/%.obj: src/%.cpp $(HDRS) | $(OBJ)
	$(CLANG) $(CXXFLAGS) -c $< -o $@

# Import libraries made from the lists in def/: names only, no code.
$(OBJ)/%.lib: def/%.def | $(OBJ)
	$(DLLTOOL) -k -m i386 -d $< -l $@

# Without stack probes, a stack frame of 4 KiB or more could skip the stack's guard page and crash
# on Windows: such frames are refused (and the build fails if the disassembly cannot be made).
$(DLL): $(OBJS) $(LIBS) | $(OUT)/Bin
	$(LLD) $(LDFLAGS) /out:$@ $(OBJS) $(LIBS)
	@asm=$$($(OBJDUMP) -d --no-show-raw-insn $@) || exit 1; \
	if printf '%s\n' "$$asm" | grep -qiE 'subl?[[:space:]]+\$$0x[0-9a-f]{4,},[[:space:]]*%esp'; then \
	  echo "error: stack frame of 4 KiB or more in $@" >&2; exit 1; fi

$(OUT)/Bin $(OUT)/Content $(OBJ):
	mkdir -p $@

clean:
	rm -rf $(OUT)
