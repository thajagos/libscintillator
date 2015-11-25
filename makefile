OBJECTS= units.o format.o psdplot.o lightyield.o spectra.o
CXXFLAGS = -g -Wall -O0 -std=c++11 -shared -fPIC `root-config --cflags`
LDLIBS=`root-config --glibs`
CXX=g++

INSTALL_LOC=/usr/local
INSTALL_NAME=root
INCLUDE_DIR=$(INSTALL_LOC)/include
LIBRARY_DIR=$(INSTALL_LOC)/lib

LIBRARY_NAME=libscintillator
FORMAT_NAME=format
PSDPLOT_NAME=psdplot
LIGHTYIELD_NAME=lightyield
SPECTRA_NAME=spectra


$(LIBRARY_NAME): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDLIBS) -o $(LIBRARY_NAME).so $(OBJECTS)
	rootcling -f $(LIBRARY_NAME).d -rml $(LIBRARY_NAME).so -rmf $(LIBRARY_NAME).rootmap $(LIBRARY_NAME).hpp linkdef.h
	
install:
	mkdir -p $(INCLUDE_DIR)/$(INSTALL_NAME)
	mkdir -p $(LIBRARY_DIR)/$(INSTALL_NAME)
	install  *.hpp $(INCLUDE_DIR)/$(INSTALL_NAME)
	install  *.so *.d *_rdict.pcm *.rootmap $(LIBRARY_DIR)/$(INSTALL_NAME)
	
uninstall:
	rm -r $(INCLUDE_DIR)/$(INSTALL_NAME)
	rm -r $(LIBRARY_DIR)/$(INSTALL_NAME)
	
clean:
	rm *.o *.so *.d *_rdict.pcm *.rootmap
	