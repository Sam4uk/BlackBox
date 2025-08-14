#include "QuectelAT.hpp"
#include <cstring>
#include <iostream>
#include <iomanip>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

#include <ctime>

using std::string;

// QuectelAT::QuectelAT() : _serial{"/dev/ttyUSB2", B115200} {};
// QuectelAT::QuectelAT() = default;

QuectelAT::QuectelAT(const string &path) : _serial{"/dev/ttyUSB2", B115200} {}

std::vector<std::string> splitByCRLF(const std::string &input) {
  std::vector<std::string> result;
  size_t start = 0;
  size_t pos;

  std::cout<<input<<std::endl;

  while ((pos = input.find("\r\n", start)) != std::string::npos) {
    result.push_back(input.substr(start, pos - start));
    start = pos + 2; // пропустити \r\n
  }

  // додаємо останній фрагмент, якщо він є
  if (start < input.size()) {
    result.push_back(input.substr(start));
  }

  return result;
}

string QuectelAT::getResponse(const string &command) {
  _serial.sendCommand(command);
  auto parts = splitByCRLF(_serial.readResponse());
  if (parts.size() > 1)
    return parts[1];
  else
    return "";
};

string QuectelAT::getCIMI() { return getResponse("AT+CIMI"); }

bool QuectelAT::test() { return getResponse("AT") == "OK"; }

void QuectelAT::GPS_on() { getResponse("AT+QGPS=1"); }

GPSData parseQGPSLOC(const std::string& input) {
  GPSData data;
  char dir_ns, dir_ew;
  std::string token;
  // const std::string& input{getResponse("AT+QGPSLOC?")};
  std::istringstream iss(input);
// std::cout<<input<<std:: endl;

  // Пропускаємо "+QGPSLOC: "
  iss.ignore(10, ' ');

  // 1. Час (HHMMSS.S)
  std::getline(iss, token, ',');
  std::tm tm = {};
  std::istringstream time_ss(token);
  time_ss >> std::get_time(&tm, "%H%M%S");

  // 2. Широта (DDMM.MMMM + N/S)
  std::getline(iss, token, ',');
  float lat_deg = std::stof(token.substr(0, 2));
  float lat_min = std::stof(token.substr(2));
  data.latitude = lat_deg + lat_min / 60.0f;
  dir_ns = token.back();

  // 3. Довгота (DDDMM.MMMM + E/W)
  std::getline(iss, token, ',');
  float lon_deg = std::stof(token.substr(0, 3));
  float lon_min = std::stof(token.substr(3));
  data.longitude = lon_deg + lon_min / 60.0f;
  dir_ew = token.back();

  if (dir_ns == 'S')
    data.latitude *= -1;
  if (dir_ew == 'W')
    data.longitude *= -1;

  // 4-9. Інші поля (HDOP, швидкість, супутники тощо)
  std::getline(iss, token, ',');
  data.hdop = std::stof(token);

  std::getline(iss, token, ',');
  data.speed = std::stof(token);

  std::getline(iss, token, ',');
  data.satellites = std::stoi(token);

  std::getline(iss, token, ',');
  data.altitude = std::stof(token);

  std::getline(iss, token, ',');
  data.geoid_height = std::stof(token);

  std::getline(iss, token, ',');
  data.data_age = std::stof(token);

  // 10. Дата (DDMMYY) — тепер додаємо її до `tm` перед створенням `timestamp`
  std::getline(iss, token, ',');
  int date = std::stoi(token);
  tm.tm_mday = date / 10000;          // День
  tm.tm_mon = (date / 100) % 100 - 1; // Місяць (0-11)
  tm.tm_year = (date % 100) + 100;    // Рік (з 2000, наприклад, 25 -> 2025)

  // Встановлюємо UTC та конвертуємо у `time_t`
  tm.tm_isdst = 0; // Без літнього часу
  data.timestamp =
      timegm(&tm); // Використовуємо `timegm` замість `mktime` (UTC)

  return data;
};

// bool QuectelAT::open() { return _serial.openPort(); }

// string QuectelAT::sendAT(const string &cmd) {
//   return _serial.sendATCommand(cmd);
// }

// #define AT_TEST()  // AT+<cmd>=?
// #define AT_READ()  // AT+<cmd>?
// #define AT_WRITE() // AT+<cmd>=<p1>[,<p2>[,<p3>[...]]]
// #define AT_EXEC()  // AT+<cmd>

// bool QuectelAT::test(const string &cmd, const string &pref) {
//   if (cmd == "")
//   std::cout<<  sendAT(pref)<<std::endl;
//   else
//     sendAT(pref + '+' + cmd+"=?");
//   return true;
//   //     return _serial.sendATCommand("AT");
//   //   return _serial.sendATCommand("AT"+'+'+cmd);
// }

// string QuectelAT::test(const string &cmd) {
//   if (cmd == "")
//     return _serial.sendATCommand("AT");
//   return _serial.sendATCommand("AT"+'+'+cmd);
// }