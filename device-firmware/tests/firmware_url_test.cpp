#include "../firmware/include/firmware_url.h"
#include <cassert>
int main() {
  const std::string host = "firmware.example";
  const std::string base = "https://" + host + "/clock-firmware/releases/";
  assert(snes::firmware_url_allowed(base + "sntl-2.1.1.bin", host));
  assert(!snes::firmware_url_allowed(base + "sntl-2.1.1.bin", ""));
  assert(!snes::firmware_url_allowed(base + "sntl-2.1.1.bin", "other.example"));
  for (auto path:{"../secret.bin", "%2e%2e/secret.bin", "x.bin?token=a", "x.bin#x", "sub/x.bin", "x.bin/", "x.txt"})
    assert(!snes::firmware_url_allowed(base + path, host));
  assert(!snes::firmware_url_allowed("http://firmware.example/clock-firmware/releases/x.bin", host));
  assert(!snes::firmware_url_allowed("https://firmware.example.evil/clock-firmware/releases/x.bin", host));
  assert(!snes::firmware_url_allowed("https://user:password@firmware.example/clock-firmware/releases/x.bin", host));
}
