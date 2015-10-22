#ifndef units_hpp
#define units_hpp

#include "TROOT.h"

// Define energy units
#define eV 1.0
#define keV 1000.0
#define MeV 1000000.0
#define GeV 1000000000.0

typedef enum energy_units { UNIT_eV, UNIT_keV, UNIT_MeV, UNIT_GeV } ENERGY_UNIT;

namespace UNITS {
	
	Double_t GetEnergyUnitValue(ENERGY_UNIT unit);
	std::string GetEnergyUnitString(ENERGY_UNIT unit);
}





#endif
