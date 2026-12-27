#define REG16(a) (*(volatile unsigned short*)(a))
#define VRAM ((volatile unsigned short*)0x06000000)
#define RGB(r,g,b) ((r)|((g)<<5)|((b)<<10))

static const char *karte[10] = {
  "###############",
  "#.....#.......#",
  "#.....#.......#",
  "#.............#",
  "#...###.......#",
  "#.........##..#",
  "#.........##..#",
  "#....#........#",
  "#....#........#",
  "###############"
};

static void rechteck(int x, int y, int w, int h, unsigned short f) {
  for (int j = y; j < y+h; j++)
    for (int i = x; i < x+w; i++) VRAM[j*240+i] = f;
}

static void feld(int x, int y) {
  rechteck(x*16, y*16, 16, 16,
    karte[y][x]=='#' ? RGB(12,7,3) : RGB(8,22,8));
}

static void figur(int x, int y) {
  rechteck(x*16+4, y*16+1, 8, 6, RGB(31,25,18));
  rechteck(x*16+3, y*16+7, 10, 8, RGB(28,4,4));
}

static void warte(void) {
  while (REG16(0x04000006) >= 160);
  while (REG16(0x04000006) < 160);
}

int main(void) {
  REG16(0x04000000) = 0x0403;
  for (int y = 0; y < 10; y++)
    for (int x = 0; x < 15; x++) feld(x, y);
  int px = 2, py = 2, pause = 0;
  figur(px, py);
  while (1) {
    warte();
    if (pause) { pause--; continue; }
    unsigned short t = ~REG16(0x04000130);
    int nx = px, ny = py;
    if (t & 0x10) nx++;
    else if (t & 0x20) nx--;
    else if (t & 0x40) ny--;
    else if (t & 0x80) ny++;
    if ((nx != px || ny != py) && karte[ny][nx] != '#') {
      feld(px, py);
      px = nx; py = ny;
      figur(px, py);
      pause = 10;
    }
  }
}
