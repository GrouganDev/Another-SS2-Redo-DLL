# Builds the module files to copy into the game folder, in the game's own layout:
#   out/Bin/<YOUR DLL NAME>.dll
#
# Requirements: MinGW32 (mingw-w64-i686-gcc) make, clang, lld-link, llvm-dlltool and llvm-objdump (known to work with LLVM 21
# and 23). This setup is made for Windows and gives access to standard libraries, unlike the GNU branch

CXX ?= g++
OUT := out
OBJ := $(OUT)/obj

# Change the name of your module file HERE
DLL := $(OUT)/Bin/ASS2R.dll

SRCS := $(wildcard src/*.cpp) $(wildcard lib/*.cpp)
HDRS := $(wildcard src/*.h) $(wildcard lib/*.h)
LIB := $(wildcard lib/*.lib)

OBJS := $(SRCS:src/%.cpp=$(OBJ)/%.obj)

CXXFLAGS := -m32 -O2 -msse2 -Wall -std=c++23
CFLAGS   := -m32 -O2 -Wall -msse2

CXXFLAGS += -I./lib

LDFLAGS  := -m32 -shared -static-libstdc++ -static-libgcc -mwindows \
            -Wl,--exclude-all-symbols \
            -lkernel32 -luser32 \


.PHONY: all clean
.DELETE_ON_ERROR:

all: $(DLL)

$(OBJ)/%.obj: src/%.cpp $(HDRS) | $(OBJ)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(DLL): $(OBJS) $(LIB) | $(OUT)/Bin
	$(CXX) $(LDFLAGS) -o $@ $(OBJS) $(LIB)

$(OUT)/Bin $(OBJ):
	mkdir -p $@

clean:
	rm -rf $(OUT)