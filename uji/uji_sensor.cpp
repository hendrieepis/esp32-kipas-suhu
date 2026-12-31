// g++ -std=c++17 -I include -I uji/tiruan uji/uji_sensor.cpp -o /tmp/sensor && /tmp/sensor
#include "dht11.h"
#include <cmath>
int gagal = 0;
void hasil(bool ok, const char *s) { gagal += !ok; printf("%s %s\n", ok ? "lolos" : "GAGAL", s); }
void kirim(std::vector<int> d) {
  sinyal = {{HIGH, 30}, {LOW, 80}, {HIGH, 80}};
  for (int x : d) for (int b = 7; b >= 0; b--) { sinyal.push_back({LOW, 54}); sinyal.push_back({HIGH, x >> b & 1 ? 70 : 24}); }
  sinyal.push_back({LOW, 54});
}
bool baca(float &c, float &l) { bool ok = bacaDht11(6, c, l); return ok; }
bool sama(float a, float b) { return std::fabs(a - b) < 0.01; }
int main() {
  float c = -99, l = -99;
  kirim({78, 0, 30, 2, 110}); hasil(baca(c, l) && sama(c, 30.2) && sama(l, 78), "30,2 derajat, lembap 78");
  kirim({52, 0, 28, 9, 90}); c = l = -99; hasil(!baca(c, l) && c == -99 && l == -99, "jumlahnya salah, angka lama tidak berubah");
  int terlama = 0; bool adaYangLolos = false;
  for (size_t n = 0; n < 83; n++) for (int macet : {HIGH, LOW}) {  // sinyalnya berhenti di tiap pulsa
    kirim({78, 0, 30, 2, 110}); sinyal.resize(n); sinyal.push_back({macet, 10000000});
    uint32_t mulai = kini; adaYangLolos |= baca(c, l); terlama = std::max<int>(terlama, kini - mulai - 20000);
  }
  hasil(!adaYangLolos, "sinyal terputus di pulsa mana pun ditolak");
  printf("interupsi mati paling lama %d mikrodetik\n", terlama); hasil(terlama < 10000, "jauh di bawah batas 300.000 mikrodetik");
  bool salah = false;
  for (size_t n = 3; n < 83; n++) { kirim({78, 0, 30, 2, 110}); sinyal.erase(sinyal.begin() + n); c = 30.2; l = 78; salah |= baca(c, l) && !(sama(c, 30.2) && sama(l, 78)); }
  hasil(!salah, "satu pulsa hilang tidak menghasilkan angka ngawur");
  printf("gagal=%d\n", gagal);
  return gagal;
}
