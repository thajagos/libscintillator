OBJECTS= format.o units.o
CXXFLAGS = -g -Wall -O0 -std=c++11 -shared -fPIC `root-config --cflags`
LDLIBS=`root-config --glibs`
CXX=g++

INSTALL_LOC=/usr/local
INSTALL_NAME=root
INCLUDE_DIR=$(INSTALL_LOC)/include
LIBRARY_DIR=$(INSTALL_LOC)/lib

PSDPLOT_NAME=psdplot
LIGHTYIELD_NAME=lightyield
SPECTRA_NAME=spectra

all: $(PSDPLOT_NAME) $(LIGHTYIELD_NAME) $(SPECTRA_NAME)


$(PSDPLOT_NAME): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(PSDPLOT_NAME).cpp -o $(PSDPLOT_NAME).so $(OBJECTS)
	rootcling -f $(PSDPLOT_NAME).d -rml $(PSDPLOT_NAME).so -rmf $(PSDPLOT_NAME).rootmap $(PSDPLOT_NAME).hpp linkdef.h
	
$(SPECTRA_NAME): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(SPECTRA_NAME).cpp -o $(SPECTRA_NAME).so $(OBJECTS)
	rootcling -f $(SPECTRA_NAME).d -rml $(SPECTRA_NAME).so -rmf $(SPECTRA_NAME).rootmap $(SPECTRA_NAME).hpp linkdef.h

$(LIGHTYIELD_NAME): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(LIGHTYIELD_NAME).cpp -o $(LIGHTYIELD_NAME).so $(OBJECTS)
	rootcling -f $(LIGHTYIELD_NAME).d -rml $(LIGHTYIELD_NAME).so -rmf $(LIGHTYIELD_NAME).rootmap $(LIGHTYIELD_NAME).hpp linkdef.h
	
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
	