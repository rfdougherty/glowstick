// Sun position (NOAA solar calculator equations; accurate to well under 0.1° for 1950-2050).
// Pure C++, unit-tested. Needs only UTC and latitude/longitude: no time zone.
#pragma once

namespace solar {

struct Pos {
  double elevation;  // degrees above the horizon (geometric, no refraction)
  double azimuth;    // degrees clockwise from north
  double hourAngle;  // degrees; negative before solar noon
};

Pos position(double unixUtc, double latDeg, double lonDeg);

struct Day {
  double noon;      // solar noon, unix UTC
  double rise;      // sunrise (upper limb at the horizon, with refraction), unix UTC
  double set;       // sunset
  bool polarDay;    // sun never sets (rise/set then = noon -/+ 12 h)
  bool polarNight;  // sun never rises (rise = set = noon)
};
// Events of the solar day that contains unixUtc at this longitude.
Day day(double unixUtc, double latDeg, double lonDeg);

// Local solar day number (days since 1970 at this longitude): changes near local midnight.
long solarDayNumber(double unixUtc, double lonDeg);

}  // namespace solar
