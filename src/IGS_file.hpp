#include <ctime>
#include <iostream>
#include <string>

using std::string;

// class IGSfile {
//   IGSfile() {};
// };

string IGSname(std::time_t time, string plane, short num,
               string ID = "XXX", bool shortName = false) {
  tm ts;
  ts = *gmtime(&time);
  if (shortName) {
    char filename[9]{};

    // YMDCXXXF.IGC
    filename[0] = char(ts.tm_year % 10 + 0x30);                       // Y
    filename[1] = char(ts.tm_mon + (ts.tm_mon < 10 ? 0x30 : 0x37));   // M
    filename[2] = char(ts.tm_mday + (ts.tm_mday < 10 ? 0x30 : 0x37)); // D
    filename[3] = 'X';                                                // id
    filename[4] = plane[0];
    filename[5] = 'X';
    filename[6] = 'X';

    // if exist

    filename[7] = char(num + (num < 10 ? 0x30 : 0x37));

    std::cout << filename << std::endl;
    return string(filename) + ".igs";
  } else {

    // 2003-06-17-XXX-ABC-02.IGC
    string result{std::to_string(ts.tm_year + 1900)}; // YYYY
    result += string("-") + (ts.tm_mon < 10 ? "0" : "") +
              std::to_string(ts.tm_mon); // MM
    result += string("-") + (ts.tm_mday < 10 ? "0" : "") +
              std::to_string(ts.tm_mday); // DD
    result += "-" + ID;

    result += "-" + plane;

    result += string("-") +
              (num < 10 ? "0" + std::to_string(num) : std::to_string(num));

    return result + ".igs";
  }
}