#include "usbTools.hpp"

#include <filesystem>

using std::string;
using std::to_string;
using std::filesystem::exists;
// using fs=std::filesystem;

string getPortPath(uint8_t start_from , uint8_t stop_on ) {
  //   uint8_t portNumber = {2};

  //   return "";
  const string                       //
      default_path{"/dev/tty"},      ///<
      baseUSB{default_path + "USB"}; ///<

  if (exists(baseUSB + to_string(0))) {
    uint8_t portNum = {start_from};
    do {
      if (portNum == stop_on)
        return default_path;
      string path{baseUSB + to_string(portNum)};

      if (exists(path))
        return path;
      else
        portNum++;

    } while (true);

    return baseUSB + to_string(0);
  }
  return default_path;
};