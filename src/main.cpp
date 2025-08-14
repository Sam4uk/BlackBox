// #include "SerialPort.hpp"
#include "IGS_file.hpp"
#include "QuectelAT.hpp"
#include <iostream>
// #include <string>

// #include <spdlog/common.h>
#include "usbTools.hpp"
#include <spdlog/common.h>
#include <spdlog/spdlog.h>

// #include <CLI/CLI.hpp>

#if defined(_WIN32)
#include <conio.h>
#include <windows.h>
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow)
#elif defined(__APPLE__)
int main(int argc, char **argv)
#elif defined(__linux)
int main(int argc, char **argv /*, char** env*/)
#else
int main(int argc, char **argv)
#endif
    try {

  spdlog::set_level(spdlog::level::trace);
  // Очікування ЮСБ
  do {
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    spdlog::trace("{}", "Очікую хоч якийсь USB");
  } while (getPortPath() == "/dev/tty");

  spdlog::trace("{}", "ЮСБ підключено");
  // spdlog::trace("{}", "Відкриваю пристрій");
  // spdlog::critical(getPortPath(2));
  GPSData gps;
  {
    // if no gps on gps

    QuectelAT quectel(getPortPath(2));
    std::string resp; //{quectel.getResponse("AT+QGPSLOC?")};
    do {
      std::this_thread::sleep_for(std::chrono::milliseconds(500));
      resp = quectel.getResponse("AT+QGPSLOC?");
    } while (resp == "");
    // if (resp != "")
    gps = parseQGPSLOC(resp);
    // std::cout << IGSname(gps.timestamp,"raspberry",15,"DR2");
  }
  IGSfile log(gps.timestamp, "PILOT_ID", "DR2");

  for (int i{0}; i < 100; i++) {
    log.put();
  }

  // for (;;) { // головний цикл
  //            //   // SerialPort serial(getPortPath(2));
  //            //   QuectelAT quectel(getPortPath(2));
  //            //   std::string resp{quectel.getResponse("AT+QGPSLOC?")};
  //            //   GPSData gps;
  //            //   if (resp != "")
  //            //     gps = parseQGPSLOC(resp);
  //            //   // quectel.test();
  //            //   // spdlog::debug("{}", quectel.getResponse("AT"));
  //            //   // spdlog::debug("CIMI {}", quectel.getCIMI());
  //            //   spdlog::debug("gps {} {},{} , {}, {} = {} HTOP {} aprox
  //            {}",
  //            //   gps.satellites,
  //            //                 gps.latitude, gps.longitude, gps.altitude,
  //   //                 asctime(gmtime(&gps.timestamp)), gps.speed, gps.hdop,
  //   //                 gps.geoid_height);

  //   std::this_thread::sleep_for(std::chrono::milliseconds(1500));
  //   spdlog::trace("{}", "Отримую дані");
  // }

  // // ЮСБ зявився
  // // Підбір порту

  // std::string test;

}

catch (const std::invalid_argument &e) {
  spdlog::error("{}\n", e.what());
  return EXIT_FAILURE;
}

catch (const std::exception &e) {
  spdlog::critical("{}\n", e.what());
  return EXIT_FAILURE;
}

catch (...) {
  spdlog::critical("ERR_OH_NO");
  // return EXIT_FAILURE;
}