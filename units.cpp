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

Double_t UNITS::GetTimeUnitValue(TIME_UNIT unit) {
	switch (unit) {
		case UNIT_ns: {
			return ns;
		}
		case UNIT_micros: {
			return micros;
		}
		case UNIT_ms: {
			return ms;
		}
		case UNIT_sec: {
			return sec;
		}
		default: {
			return NAN;
		}
	}
}

std::string UNITS::GetTimeUnitString(TIME_UNIT unit) {
	switch (unit) {
		case UNIT_ns: {
			return "ns";
		}
		case UNIT_micros: {
			return "μs";
		}
		case UNIT_ms: {
			return "ms";
		}
		case UNIT_sec: {
			return "sec";
		}
		default: {
			return NULL;
		}
	}
}
