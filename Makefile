# Builds the three files to copy into the game folder, in the game's own layout:
#   out/Bin/<YOUR DLL NAME>.dll
#
# Requirements: GNU make, clang, lld-link, llvm-dlltool, llvm-objdump, and xwin (known to work with LLVM 21
# and 23). It's recommended that Windows users use Git Bash.


ifeq ($(OS),Windows_NT)
	#Windows

    #Default: C:\Program Files\Microsoft Visual Studio\<YEAR>\Community\VC\Tools\MSVC\<VERSION_NUM>
    MSVC := C:/PROGRA~1/MICROS~3/2022/COMMUN~1/VC/Tools/MSVC/1444~1.352

    # Default: "C:\Program Files (x86)\Windows Kits\10"
    SDK  := C:/PROGRA~2/WI3CF2~1\10

    # Version number found in "C:\Program Files (x86)\Windows Kits\10\Lib"
    SDKVER := 10.0.22621.0

    WINLIBS := $(MSVC)/lib/x86/vcruntime.lib \
    		   $(SDK)/Lib/$(SDKVER)/ucrt/x86/ucrt.lib \
    		   $(SDK)/Lib/$(SDKVER)/um/x86/kernel32.lib \
    		   $(SDK)/Lib/$(SDKVER)/um/x86/user32.lib \
    		   $(SDK)/Lib/$(SDKVER)/um/x86/dbghelp.lib \
			   $(SDK)/Lib/$(SDKVER)/um/x86/uuid.lib

    CXXPATHS := $(MSVC)/include \
    			$(SDK)/Include/$(SDKVER)/ucrt \
    			$(SDK)/Include/$(SDKVER)/shared \
    			$(SDK)/Include/$(SDKVER)/um \

    LDS := $(MSVC)/lib/x86 \
    	   $(SDK)/Lib/$(SDKVER)/ucrt/x86 \
    	   $(SDK)/Lib/$(SDKVER)/um/x86

	# Make sure your version of clang is 21 or above
   	CLANG   ?= clang
    OBJDUMP ?= llvm-objdump
else
	#Linux

    # If your xwin installation is elsewhere, change this path
    XWIN := $(HOME)/xwin

    WINLIBS :=  $(XWIN)/sdk/lib/ucrt/x86/ucrt.lib \
				$(XWIN)/crt/lib/x86/vcruntime.lib \
				$(XWIN)/sdk/lib/um/x86/kernel32.lib \
				$(XWIN)/sdk/lib/um/x86/user32.lib \
				$(XWIN)/sdk/lib/um/x86/uuid.lib \
				$(XWIN)/sdk/lib/um/x86/dbghelp.lib

    CXXPATHS := $(XWIN)/crt/include \
				$(XWIN)/sdk/include/ucrt \
				$(XWIN)/sdk/include/shared \
				$(XWIN)/sdk/include/um \

	LDS := $(XWIN)/crt/lib/x86 \
           $(XWIN)/sdk/lib/ucrt/x86 \
           $(XWIN)/sdk/lib/um/x86

    # Make sure your version of clang is 21 or above
    CLANG   ?= clang-21
    OBJDUMP ?= llvm-objdump-21
endif

OUT  := out
OBJ  := $(OUT)/obj

GAMELIBS := lib/Core.lib \
			lib/Engine.lib \
			lib/Sam2Game.lib \

# Change the name of your module file HERE
DLL  := $(OUT)/Bin/ASS2R.dll

SRCS := $(wildcard src/*.cpp)
HDRS := $(wildcard src/*.h) $(wildcard src/thirdparty/*.h)
OBJS := $(SRCS:src/%.cpp=$(OBJ)/%.obj)


LIBS := -Wl,$(WINLIBS) -Wl,$(GAMELIBS)



CXXFLAGS := --target=i686-pc-windows-msvc -O2 -msse2 -fms-extensions \
            $(addprefix -isystem, $(CXXPATHS)) \
            -fno-exceptions -fno-rtti -fno-stack-protector -mno-stack-arg-probe \
            -Wall -Wno-unused-function -Wno-missing-braces

CXXFLAGS += -I./lib -I./src/thirdparty



LDFLAGS := -fuse-ld=lld \
           -Wl,/dll -Wl,/noimplib -Wl,/entry:_DllMainCRTStartup \
           -Wl,/subsystem:windows -Wl,/safeseh:no \
           -Wl,/libpath:$(LDS)


.PHONY: all clean
.DELETE_ON_ERROR:

all: $(DLL)

$(OBJ)/%.obj: src/%.cpp $(HDRS) | $(OBJ)
	$(CLANG) $(CXXFLAGS) -c $< -o $@

$(DLL): $(OBJS) | $(OUT)/Bin
	$(CLANG) $(CXXFLAGS) $(LDFLAGS) -Wl,/out:$@ $(OBJS) $(LIBS)

$(OUT)/Bin $(OBJ):
	mkdir -p $@

clean:
	rm -rf $(OUT)
