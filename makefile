TARGET=psdplot
OBJECTS= format.o units.o
CXXFLAGS = -g -Wall -O0 -std=c++11 -shared -fPIC `root-config --cflags`
LDLIBS=`root-config --glibs`
CXX=g++

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(TARGET).cpp -o $(TARGET).so $(OBJECTS)
	rootcling -f psdplot.d -rml $(TARGET).so -rmf $(TARGET).rootmap $(TARGET).hpp linkdef.h