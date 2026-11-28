TARGET      := hello_ps4
TITLE_ID    := ABPD00001
TITLE       := Hello PS4
APP_VERSION := 01.00

CC      := $(ORBISDEV)/bin/orbis-clang
CFLAGS  := -I$(ORBISDEV)/usr/include -O2 -std=c11
LDFLAGS := -L$(ORBISDEV)/usr/lib -Wl,--allow-shlib-undefined \
           -lc -lkernel -lSceUserService -lScePad -lSDL2 -lpthread

OBJS := eboot.bin

all: eboot.bin

eboot.bin: main.c
	$(CC) $(CFLAGS) main.c -o eboot.elf $(LDFLAGS)
	$(ORBISDEV)/bin/orbis-objcopy -O binary eboot.elf eboot.bin

package: eboot.bin
	mksfo "$(TITLE)" param.sfo
	mksfo --sfo_fingerprint=TRUE "Short" short.sfo 2>/dev/null || true
	$(ORBISDEV)/bin/ps4-pkg-create --sce-type=1 --app-type=2 \
		--content-id=IV0001-$(TITLE_ID)_00-0000000000000000 \
		--passcode=00000000000000000000000000000000 \
		--files "$(TITLE_ID)_00-0000000000000000=sce_sys/param.sfo:param.sfo" \
		--files "eboot.bin=app0/eboot.bin" \
		out.pkg

clean:
	rm -f eboot.elf eboot.bin param.sfo out.pkg
