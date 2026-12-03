# vid_waitvbl sample - KallistiOS Makefile
#
#   make        : vid_waitvbl.elf を作成
#   make cdi    : Flycast / 実機 (焼き込み) 用の vid_waitvbl.cdi を作成
#   make run    : Flycast で ELF を起動
#   make clean  : 生成物を削除

TARGET  = vid_waitvbl.elf
OBJS    = main.o
PROJECT = vid_waitvbl

FLYCAST ?= /c/flycast/flycast.exe

KOS_CFLAGS += -Wall -Wextra

all: rm-elf $(TARGET)

include $(KOS_BASE)/Makefile.rules

clean: rm-elf
	-rm -f $(OBJS) $(PROJECT).bin 1ST_READ.BIN IP.BIN $(PROJECT).iso $(PROJECT).cdi
	-rm -rf cd_root

rm-elf:
	-rm -f $(TARGET)

$(TARGET): $(OBJS)
	kos-cc -o $(TARGET) $(OBJS)

# ---- CDI イメージ作成 ----
$(PROJECT).bin: $(TARGET)
	$(KOS_OBJCOPY) -R .stack -O binary $(TARGET) $@

1ST_READ.BIN: $(PROJECT).bin
	$(KOS_BASE)/utils/scramble/scramble $< $@

IP.BIN:
	PATH="$$PATH:/c/DreamSDK/mingw64/bin" $(KOS_BASE)/utils/makeip/makeip -g "VID WAITVBL SAMPLE" $@

$(PROJECT).iso: 1ST_READ.BIN IP.BIN
	rm -rf cd_root
	mkdir -p cd_root
	cp 1ST_READ.BIN cd_root/
	mkisofs -C 0,11702 -V $(PROJECT) -G IP.BIN -r -J -l -o $@ cd_root

$(PROJECT).cdi: $(PROJECT).iso
	cdi4dc $< $@ > /dev/null

cdi: $(PROJECT).cdi

# ---- Flycast で起動 ----
run: $(TARGET)
	"$(FLYCAST)" "$(abspath $(TARGET))" &

run-cdi: $(PROJECT).cdi
	"$(FLYCAST)" "$(abspath $(PROJECT).cdi)" &

.PHONY: all clean rm-elf cdi run run-cdi
