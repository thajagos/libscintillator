OBJECTS= files.o format.o lifetime.o lightyield.o psdplot.o  spectra.o statistics.o units.o utilities.o
CXXFLAGS = -g -Wall -O0 -std=c++11 -shared -fPIC `root-config --cflags`
LDLIBS=`root-config --glibs`
CXX=g++

INSTALL_LOC=/usr/local
INSTALL_NAME=root
INCLUDE_DIR=$(INSTALL_LOC)/include
LIBRARY_DIR=$(INSTALL_LOC)/lib

LIBRARY_NAME=scintillator
FORMAT_NAME=format
PSDPLOT_NAME=psdplot
LIGHTYIELD_NAME=lightyield
SPECTRA_NAME=spectra


$(LIBRARY_NAME): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDLIBS) -o lib$(LIBRARY_NAME).so $(OBJECTS)
	rootcling -f lib$(LIBRARY_NAME).d -rml lib$(LIBRARY_NAME).so -rmf lib$(LIBRARY_NAME).rootmap $(LIBRARY_NAME).hpp linkdef.h
	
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
	