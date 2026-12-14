#program name
PROGRAM=player
#build file
OBJDIR = build

#c++ compiler
CC = g++

# Build with `make local` or `make ENABLE_DEBUG_DRAW=1` to enable local debug_draw_*
CFLAGS = -std=c++23 -O3 -Wall -c -Wno-reorder
ifdef ENABLE_DEBUG_DRAW
CFLAGS += -DENABLE_DEBUG_DRAW
endif
CSOURCES := $(wildcard **/*.cpp) $(wildcard *.cpp)
COBJECTS := $(patsubst %.cpp,$(OBJDIR)/%.o,$(subst /,/,$(CSOURCES)))
reverse =  $(subst /,/,$(patsubst $(OBJDIR)/%.o,%.cpp,$1))

#linker
LINKER = g++
LFLAGS = 
INCLUDE = -Iproboj -I.


# colors
Color_Off='\033[0m'
Black='\033[1;30m'
Red='\033[1;31m'
Green='\033[1;32m'
Yellow='\033[1;33m'
Blue='\033[1;34m'
Purple='\033[1;35m'
Cyan='\033[1;36m'
White='\033[1;37m'

.PHONY: all local clean $(PROGRAM).zip

all: $(PROGRAM) $(PROGRAM).zip

local: clean
	@$(MAKE) ENABLE_DEBUG_DRAW=1 $(PROGRAM)

$(PROGRAM): $(COBJECTS) $(NOBJECTS)
	@$(LINKER) $(COBJECTS) $(NOBJECTS) -o $@ $(LFLAGS)
	@echo -e $(Yellow)"Linking complete!"$(Color_Off)


.SECONDEXPANSION:

$(COBJECTS): $$(call reverse,$$@)
	@mkdir -p $(dir $@)
	@echo -e $(Blue)"C++ compiling "$(Purple)$<$(Color_Off)

	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@
	@echo -e $(Blue)"C++ compiled "$(Purple)$<$(Blue)" successfully!"$(Color_Off)

$(PROGRAM).zip:
	@echo -e $(Blue)"Making zip archive "$(Purple)$<$(Color_Off)
	@zip $(PROGRAM) proboj/* *.cpp *.h Makefile

clean:
	@rm -rf $(PROGRAM) $(OBJDIR)
	@echo -e $(Cyan)"Cleaning Complete!"$(Color_Off)
