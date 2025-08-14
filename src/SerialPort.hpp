#include <string>
#include <termios.h>
using std::string;
class SerialPort {
private:
  int _port_descriptor;
  string _portName;
  speed_t _baudRate;

public:
  SerialPort(const string &port, speed_t baud = B9600);
  ~SerialPort();
  bool openPort();
  void closePort();
  bool sendCommand(const string& command);
  string readResponse(int timeout_ms = 1000);
  string sendATCommand(const string &command, int timeout_ms = 1000);
};