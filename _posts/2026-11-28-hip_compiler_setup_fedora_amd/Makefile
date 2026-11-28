HIP_CPP_SOURCES = $(wildcard test_hip*.cpp)
HIP_CPP_TARGETS = $(patsubst %.cpp,%.exe,$(HIP_CPP_SOURCES))

TARGETS = $(HIP_CPP_TARGETS)

default: $(TARGETS)

%.exe: %.cpp
	hipcc -lamdhip64 $< -o $@

clean:
	rm -f $(TARGETS)
