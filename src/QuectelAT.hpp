#pragma once
#include "SerialPort.hpp"

// Test the existence of corresponding Write
// Test Command
//  AT+<cmd>=?
//  Command and to give information about
// the type, value, or range of its parameter.
// Check the current parameter value of a
// Read Command
//  AT+<cmd>?
// corresponding Write Command.
// Write Command
//  AT+<cmd>=<p1>[,<p2>[,<p3>[...]]] Set user-definable parameter value.
// Return a specific information parameter or
// Execution Command
//  AT+<cmd>
// perform a specific action.

#define AT_TEST()  // AT+<cmd>=?
#define AT_CMD()   // AT+<cmd>
#define AT_WRITE() // AT+<cmd>=<p1>[,<p2>[,<p3>[...]]]
#define AT_EXEC()  // AT+<cmd>

struct GPSData {
  time_t timestamp;   // Повна дата та час у секундах (UTC)
  float latitude;     // Широта у градусах
  float longitude;    // Довгота у градусах
  float hdop;         // HDOP
  float speed;        // Швидкість у км/год
  int satellites;     // Кількість супутників
  float altitude;     // Висота у метрах
  float geoid_height; // Геоїдальна висота
  float data_age;     // Вік даних у секундах
  // Поле `date` більше не потрібне, тому що дата тепер у timestamp!
};

GPSData parseQGPSLOC(const std::string& input);

class QuectelAT {

public:
  // QuectelAT();
  QuectelAT(const string &path);
  bool test();
  string getResponse(const string &command);
  string getCIMI();
  /// AT+QGPSCFG=?
  /// AT+QGPS=1
  void GPS_on();



  // bool open();
  // string sendAT(const string &cmd);
  // // string test(const string &cmd = "");
  // bool test(const string &cmd,const string &pref="AT");
  // void read();
  // void write();
  // void exec();
private:
  SerialPort _serial;
};