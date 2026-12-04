# Find every .dot file in any subdirectory (DFA/, NFA/, ...)
DOTS := $(shell find . -name '*.dot')
PS   := $(DOTS:.dot=.ps)
JPGS := $(DOTS:.dot=.jpg)

.PHONY: all clean
all: $(JPGS)

# graph.dot -> graph.ps
%.ps: %.dot
	dot -Tps:cairo $< -o $@

# graph.ps -> graph.jpg
%.jpg: %.ps
	magick $< $@

# Keep the .ps files (Make deletes intermediate files otherwise)
.SECONDARY: $(PS)

clean:
	rm -f $(PS) $(JPGS)
