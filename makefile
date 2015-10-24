TARGET=psdplot
OBJECTS= format.o units.o
CXXFLAGS = -g -Wall -O0 -std=c++11 -shared -fPIC `root-config --cflags`
LDLIBS=`root-config --glibs`
CXX=g++

INSTALL_LOC=/usr/local
INSTALL_NAME=root
INCLUDE_DIR=$(INSTALL_LOC)/include
LIBRARY_DIR=$(INSTALL_LOC)/lib

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(TARGET).cpp -o $(TARGET).so $(OBJECTS)
	rootcling -f psdplot.d -rml $(TARGET).so -rmf $(TARGET).rootmap $(TARGET).hpp linkdef.h
	
install:
	mkdir -p $(INCLUDE_DIR)/$(INSTALL_NAME)
	mkdir -p $(LIBRARY_DIR)/$(INSTALL_NAME)
	install  *.hpp $(INCLUDE_DIR)/$(INSTALL_NAME)
	install  $(TARGET).so $(TARGET).d $(TARGET)_rdict.pcm $(TARGET).rootmap $(LIBRARY_DIR)/$(INSTALL_NAME)
	
uninstall:
	rm -r $(INCLUDE_DIR)/$(INSTALL_NAME)
	rm -r $(LIBRARY_DIR)/$(INSTALL_NAME)
	
clean:
	rm *.o $(TARGET).so $(TARGET).d $(TARGET)_rdict.pcm $(TARGET).rootmap
	