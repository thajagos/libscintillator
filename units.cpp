#include "units.hpp"

Double_t UNITS::GetEnergyUnitValue(ENERGY_UNIT unit) {
	
	switch (unit) {
		case UNIT_eV: {
			return eV;
		}
		case UNIT_keV: {
			return keV;
		}
		case UNIT_MeV: {
			return MeV;
		}
		case UNIT_GeV: {
			return GeV;
		}
		default: {
			return NAN;
		}
	}
}

std::string UNITS::GetEnergyUnitString(ENERGY_UNIT unit) {
	switch (unit) {
		case UNIT_eV: {
			return "eV";
		}
		case UNIT_keV: {
			return "keV";
		}
		case UNIT_MeV: {
			return "MeV";
		}
		case UNIT_GeV: {
			return "GeV";
		}
		default: {
			return NULL;
		}
	}
}
