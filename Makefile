TARGET	= dangan_dc.elf
OBJS	= dangan_dc.o romdisk.o
KOS_LOCAL_LIBS = -lkmg -lkosutils -lpng -lz -lm

all: rm-elf $(TARGET)
include $(KOS_BASE)/Makefile.rules

clean:
	-rm -f $(TARGET) $(OBJS) romdisk.img romdisk.o

rm-elf:
	-rm -f $(TARGET)

$(TARGET): $(OBJS)
	$(KOS_CC) $(KOS_CFLAGS) $(KOS_LDFLAGS) -o $(TARGET) $(KOS_START) $(OBJS) $(KOS_LIBS) -lkmg -lkosutils -lm -lgcc
romdisk.img:
	$(KOS_GENROMFS) -f romdisk.img -d romdisk -v

romdisk.o: romdisk.img
	$(KOS_BASE)/utils/bin2o/bin2o romdisk.img romdisk romdisk.o

run: $(TARGET)
	$(KOS_LOADER) $(TARGET)
