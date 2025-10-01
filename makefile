# Kate Tang

CFLAGS= -std=c99 -pedantic -Wformat -Wreturn-type -I./librx -I./xfiles
LDFLAGS= -L. 
LIBS= -lrx  -lncursesw  -lm

all:  tags headers lab3


headers: *.c tags
	./headers.sh

tags: *.c
	ctags -R .

lab3: lab3.o bits.o sim.o input.o output.o text.o graphics.o n2.o 
	gcc -g -o $@ $^  $(LDFLAGS) $(LIBS)

proto3_physics: proto3_physics.o
	gcc -g -o $@ $^  $(LDFLAGS) $(LIBS)

proto1_iterator: proto1_iterator.o
	gcc -g -o $@ $^  $(LDFLAGS) $(LIBS)

proto5_addRock: proto5_addRock.o
	gcc -g -o $@ $^  $(LDFLAGS) $(LIBS)

proto4_input: proto4_input.o
	gcc -g -o $@ $^  $(LDFLAGS) $(LIBS)

proto2_gameon: proto2_gameon.o
	gcc -g -o $@ $^  $(LDFLAGS) $(LIBS)

#rule that makes zip file
lab3.zip: *.c *.h *.a n2.o README_LAB2 makefile
	zip $@ $^
	# self-test is required: first remove old install folder
	rm -rf install
	# create the install folder
	mkdir install
	# unzip to the install folder
	unzip $@ -d install
	# make ONLY the lab3 target, not lab2.zip
	# make all other things that get graded too (never the zip!)
	# the above means things like stuff and all prototypes
	# LOOK FOR ERRORS BELOW HERE
	make -C install -r lab3
	# LOOK FOR BUILD ERRORS ABOVE HERE
	# coelinux has a race condition so we call sleep to fix that
	sleep 1
	# Finally: remove install folder so we don't accidentally use it
	rm -rf install


# this is our master compiler rule to generate .o files.
# It needs all 4 warnings


%.o:%.c *.h
	gcc $(CFLAGS) -g -c $< -o $@







