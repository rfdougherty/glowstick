#include "solar.h"

#include <cmath>

namespace solar {

namespace {

constexpr double kDeg = M_PI / 180.0;

struct Core {
  double decl;  // radians
  double eot;   // equation of time, minutes
};

Core core(double unixUtc) {
  const double jd = unixUtc / 86400.0 + 2440587.5;
  const double T = (jd - 2451545.0) / 36525.0;
  const double L0 = std::fmod(280.46646 + T * (36000.76983 + T * 0.0003032), 360.0);
  const double M = 357.52911 + T * (35999.05029 - 0.0001537 * T);
  const double e = 0.016708634 - T * (0.000042037 + 0.0000001267 * T);
  const double Mr = M * kDeg;
  const double C = std::sin(Mr) * (1.914602 - T * (0.004817 + 0.000014 * T)) +
                   std::sin(2 * Mr) * (0.019993 - 0.000101 * T) + std::sin(3 * Mr) * 0.000289;
  const double trueLong = L0 + C;
  const double omega = 125.04 - 1934.136 * T;
  const double lambda = trueLong - 0.00569 - 0.00478 * std::sin(omega * kDeg);
  const double eps0 = 23.0 + (26.0 + (21.448 - T * (46.815 + T * (0.00059 - T * 0.001813))) / 60.0) / 60.0;
  const double eps = (eps0 + 0.00256 * std::cos(omega * kDeg)) * kDeg;
  Core c;
  c.decl = std::asin(std::sin(eps) * std::sin(lambda * kDeg));
  const double y = std::pow(std::tan(eps / 2), 2);
  const double L0r = L0 * kDeg;
  c.eot = 4.0 / kDeg *
          (y * std::sin(2 * L0r) - 2 * e * std::sin(Mr) + 4 * e * y * std::sin(Mr) * std::cos(2 * L0r) -
           0.5 * y * y * std::sin(4 * L0r) - 1.25 * e * e * std::sin(2 * Mr));
  return c;
}

double noonFor(double dayStartUtc, double lonDeg) {
  // Iterate once so the equation of time is evaluated at noon itself.
  double noon = dayStartUtc + (720.0 - 4.0 * lonDeg) * 60.0;
  noon = dayStartUtc + (720.0 - 4.0 * lonDeg - core(noon).eot) * 60.0;
  return dayStartUtc + (720.0 - 4.0 * lonDeg - core(noon).eot) * 60.0;
}

// Hour angle (degrees) of the sun at the standard rise/set altitude, or NaN-like flags.
double eventHourAngle(double t, double latDeg, int* polar) {
  const Core c = core(t);
  const double lat = latDeg * kDeg;
  const double cosH = std::cos(90.833 * kDeg) / (std::cos(lat) * std::cos(c.decl)) - std::tan(lat) * std::tan(c.decl);
  if (cosH < -1) {
    *polar = 1;  // always up
    return 180;
  }
  if (cosH > 1) {
    *polar = -1;  // always down
    return 0;
  }
  *polar = 0;
  return std::acos(cosH) / kDeg;
}

}  // namespace

Pos position(double unixUtc, double latDeg, double lonDeg) {
  const Core c = core(unixUtc);
  const double minutes = std::fmod(unixUtc, 86400.0) / 60.0;
  double tst = std::fmod(minutes + c.eot + 4.0 * lonDeg, 1440.0);
  if (tst < 0) tst += 1440.0;
  double ha = tst / 4.0 - 180.0;
  const double lat = latDeg * kDeg, har = ha * kDeg;
  double cz = std::sin(lat) * std::sin(c.decl) + std::cos(lat) * std::cos(c.decl) * std::cos(har);
  cz = std::fmax(-1.0, std::fmin(1.0, cz));
  const double zen = std::acos(cz);
  Pos p;
  p.elevation = 90.0 - zen / kDeg;
  p.hourAngle = ha;
  const double sz = std::sin(zen);
  if (sz < 1e-9) {
    p.azimuth = 180.0;
  } else {
    double ca = (std::sin(lat) * cz - std::sin(c.decl)) / (std::cos(lat) * sz);
    ca = std::fmax(-1.0, std::fmin(1.0, ca));
    double az = std::acos(ca) / kDeg;
    p.azimuth = ha > 0 ? std::fmod(az + 180.0, 360.0) : std::fmod(540.0 - az, 360.0);
  }
  return p;
}

long solarDayNumber(double unixUtc, double lonDeg) {
  return (long)std::floor((unixUtc + lonDeg / 15.0 * 3600.0) / 86400.0);
}

Day day(double unixUtc, double latDeg, double lonDeg) {
  // UTC midnight of the local solar day.
  const double dayStart = (double)solarDayNumber(unixUtc, lonDeg) * 86400.0;
  Day d{};
  d.noon = noonFor(dayStart, lonDeg);
  int polar = 0;
  double H = eventHourAngle(d.noon, latDeg, &polar);
  d.polarDay = polar == 1;
  d.polarNight = polar == -1;
  // Refine each event with the declination at that time.
  int p2;
  const double hr = polar ? H : eventHourAngle(d.noon - H * 240.0, latDeg, &p2);
  const double hs = polar ? H : eventHourAngle(d.noon + H * 240.0, latDeg, &p2);
  d.rise = d.noon - hr * 240.0;  // 4 minutes per degree
  d.set = d.noon + hs * 240.0;
  return d;
}

}  // namespace solar
