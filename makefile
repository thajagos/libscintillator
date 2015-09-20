TARGET=psdplot
OBJECTS= 
CXXFLAGS = -g -Wall -O0 -std=c++11 -shared -fPIC `root-config --cflags`
LDLIBS=`root-config --glibs`
CXX=g++

$(TARGET): $(OBJECTS)
	$(CXX) $(TARGET).cpp -o $(TARGET).so $(CXXFLAGS) $(LDLIBS) 