#ifndef units_hpp
#define units_hpp

#include "TROOT.h"

// Define energy units
#define eV 	1.0
#define keV 1000.0
#define MeV 1000000.0
#define GeV 1000000000.0

// Define time units
#define ns 		0.000000001
#define micros 	0.000001
#define ms 		0.001
#define sec		1.0

typedef enum energy_units { UNIT_eV, UNIT_keV, UNIT_MeV, UNIT_GeV } ENERGY_UNIT;

typedef enum time_units { UNIT_ns, UNIT_micros, UNIT_ms, UNIT_sec } TIME_UNIT;

namespace UNITS {
	
	Double_t GetEnergyUnitValue(ENERGY_UNIT unit);
	std::string GetEnergyUnitString(ENERGY_UNIT unit);
	
	Double_t GetTimeUnitValue(TIME_UNIT unit);
	std::string GetTimeUnitString(TIME_UNIT unit);
}





#endif
