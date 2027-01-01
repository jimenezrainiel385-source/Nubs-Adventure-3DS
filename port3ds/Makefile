include $(DEVKITARM)/3ds_rules
ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS := $(ARCH) -O2 -mword-relocations -ffunction-sections -D__3DS__ -I$(CTRULIB)/include
CXXFLAGS := $(CFLAGS) -std=gnu++17 -fno-exceptions -fno-rtti -Wall -Wno-misleading-indentation

nubs.3dsx: nubs.elf nubs.smdh ; 3dsxtool nubs.elf $@ --smdh=nubs.smdh --romfs=romfs
nubs.smdh: ; smdhtool --create "Nubs Adventure" "Incremento 1" "Uso privado" $(CTRULIB)/default_icon.png $@
nubs.elf: main.o vorbis.o ; $(CXX) -specs=3dsx.specs $(ARCH) $^ -L$(CTRULIB)/lib -lcitro2d -lcitro3d -lctru -lm -o $@
main.o: source/main.cpp source/game.hpp source/core.hpp source/actors.hpp source/effects.hpp source/camera.hpp source/env.hpp source/dialog.hpp ; $(CXX) $(CXXFLAGS) -c $< -o $@
vorbis.o: source/vorbis.c ; $(CC) $(CFLAGS) -c $< -o $@
