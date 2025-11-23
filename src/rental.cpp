#include "rental.h"
#include <sstream>
#include <iomanip>
#include <ctime>

static std::string timePointToStr(const std::chrono::system_clock::time_point &tp)
{
    time_t t = std::chrono::system_clock::to_time_t(tp);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
    return std::string(buf);
}

static std::chrono::system_clock::time_point strToTimePoint(const std::string &s)
{
    tm tm = {};
    std::istringstream ss(s);
    ss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");
    return std::chrono::system_clock::from_time_t(mktime(&tm));
}

std::string Rental::toCSV() const
{
    std::ostringstream oss;
    oss << rentalId << "," << vehicleId << "," << customerName << "," << customerPhone << "," << timePointToStr(startTime) << "," << timePointToStr(endTime) << "," << distanceKm << "," << cost << "," << (closed ? 1 : 0);
    return oss.str();
}

Rental Rental::fromCSV(const std::string &line)
{
    std::istringstream iss(line);
    std::string tok;
    Rental r;
    getline(iss, r.rentalId, ',');
    getline(iss, r.vehicleId, ',');
    getline(iss, tok, ',');
    r.startTime = strToTimePoint(tok);
    getline(iss, tok, ',');
    r.endTime = strToTimePoint(tok);
    getline(iss, tok, ',');
    r.distanceKm = stod(tok);
    getline(iss, tok, ',');
    r.cost = stod(tok);
    getline(iss, tok, ',');
    r.closed = (tok == "1");
    return r;
}