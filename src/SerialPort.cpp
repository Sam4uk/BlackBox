#include "SerialPort.hpp"
#include <iostream>
#include <stdexcept>

// #include <string>
// #include <vector>
// #include <cstring>
#include <fcntl.h>
#include <unistd.h>
SerialPort::SerialPort(const string &port, speed_t baud)
    : _port_descriptor{-1}, _baudRate{baud}, _portName{port} {
  // std::cout << __PRETTY_FUNCTION__ << std::endl;
  openPort();
}

SerialPort::~SerialPort() = default;

bool SerialPort::openPort() {
  _port_descriptor = open(_portName.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);

  if (-1 == _port_descriptor) {
    std::cerr << "Помилка відкриття порту " << _portName << std::endl;
    return false;
  }

  // Налаштування параметрів порту

  struct termios options;
  tcgetattr(_port_descriptor, &options);
  cfsetispeed(&options, _baudRate);
  cfsetospeed(&options, _baudRate);

  options.c_cflag |= (CLOCAL | CREAD);
  options.c_cflag &= ~PARENB;
  options.c_cflag &= ~CSTOPB;
  options.c_cflag &= ~CSIZE;
  options.c_cflag |= CS8;
  options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
  options.c_oflag &= ~OPOST;

  options.c_cc[VMIN] = 0;
  options.c_cc[VTIME] = 10;
  // throw std::runtime_error("Помилка відкриття порту ")

  if (tcsetattr(_port_descriptor, TCSANOW, &options) == -1) {
    std::cerr << "Помилка налаштування порту" << std::endl;
    closePort();
    return false;
  }
  return true;
}

void SerialPort::closePort() {
  if (-1 != _port_descriptor) {
    // close(_port_descriptor);
    _port_descriptor = -1;
  }
}

bool SerialPort::sendCommand(const string &command) {
  if (_port_descriptor == -1) {
    std::cerr << "Порт не відкритий" << std::endl;
    return false;
  }

  string fullCommand = command + "\r";
  int bytesWritten =
      write(_port_descriptor, fullCommand.c_str(), fullCommand.length());
  if (bytesWritten < 0) {
    std::cerr << "Помилка відправки команди" << std::endl;
    return false;
  }

  return true;
}

string SerialPort::readResponse(int timeout_ms) {
  if (-1 == _port_descriptor) {
    return "Порт не відкритий";
  }

  fd_set set;

  FD_ZERO(&set);
  FD_SET(_port_descriptor, &set);

  struct timeval timeout;
  timeout.tv_sec = timeout_ms / 1000;
  timeout.tv_usec = (timeout_ms % 1000) * 1000;

  char buffer[256]; //! TODO
  string response;
  while (select(_port_descriptor + 1, &set, nullptr, nullptr, &timeout) > 0) {
    int bytesRead = read(_port_descriptor, buffer, sizeof(buffer) - 1);
    if (bytesRead > 0) {
      buffer[bytesRead] = '\0';
      response += buffer;
    } else
      break;
  }

  return response;
}

string SerialPort::sendATCommand(const string &command, int timeout_ms) {
  if (!sendCommand(command))
    return "Помилка відправки команди";
  //   }
  return readResponse(timeout_ms);
};
