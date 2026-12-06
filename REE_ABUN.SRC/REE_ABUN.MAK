PROJ	=REE_ABUN
DEBUG	=0
CC	=qcl
CFLAGS_G	= /AL /W1 /Ze 
CFLAGS_D	= /Zi /Zr /Gi$(PROJ).mdt /Od 
CFLAGS_R	= /O /Ot /DNDEBUG 
CFLAGS	=$(CFLAGS_G) $(CFLAGS_R)
LFLAGS_G	= /CP:0xfff /NOI /SE:0x80 /ST:0x7530 
LFLAGS_D	= /CO /INCR 
LFLAGS_R	= 
LFLAGS	=$(LFLAGS_G) $(LFLAGS_R)
RUNFLAGS	=
OBJS_EXT = 	
LIBS_EXT = 	

.asm.obj: ; $(AS) $(AFLAGS) -c $*.asm

all:	$(PROJ).EXE

main.obj:	main.c $(H)

getdata.obj:	getdata.c $(H)

dcnv_tra.obj:	dcnv_tra.c $(H)

select_d.obj:	select_d.c $(H)

getline.obj:	getline.c $(H)

instring.obj:	instring.c $(H)

conc_ree.obj:	conc_ree.c $(H)

matinv.obj:	matinv.c $(H)

$(PROJ).EXE:	main.obj getdata.obj dcnv_tra.obj select_d.obj getline.obj instring.obj \
	conc_ree.obj matinv.obj $(OBJS_EXT)
	echo >NUL @<<$(PROJ).crf
main.obj +
getdata.obj +
dcnv_tra.obj +
select_d.obj +
getline.obj +
instring.obj +
conc_ree.obj +
matinv.obj +
$(OBJS_EXT)
$(PROJ).EXE

$(LIBS_EXT);
<<
	qlink $(LFLAGS) @$(PROJ).crf

run: $(PROJ).EXE
	$(PROJ) $(RUNFLAGS)

