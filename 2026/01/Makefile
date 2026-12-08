CXX = g++
CXXFLAGS = --std=c++23 -pedantic -Wall -Wextra

GOLD_FILES   := $(wildcard test/*.gold)
TEST_TARGETS := $(patsubst test/%.gold,test%,$(GOLD_FILES))

.PHONY: all clean test $(TEST_TARGETS)

all: a.out

a.out: solution.cxx
	$(CXX) $(CXXFLAGS) $<

test: $(TEST_TARGETS)

$(TEST_TARGETS): test%: a.out
	@cd test; \
	../a.out < $*.in > $*.out; \
	diff --color=always $*.gold $*.out \
	&& printf '\033[1;42m ✓ %s \033[0m\n' "$*" \
	|| printf '\033[1;41m ✗ %s \033[0m\n' "$*"

clean:
	rm -vf a.out test/*.out
