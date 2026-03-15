void japan(int n, int n2, int n3, int n4, int n5, int n6) {
  bool grid[3][3];
  int row[3] = { n, n2, n3 };
  int col[3] = { n4, n5, n6 };
  for (unsigned int mask = 0; mask < 512; mask++) {
    for (int i = 0; i < 9; i++) grid[i / 3][i % 3] = (mask >> i) & 1;
    bool ok = true;
    for (int r = 0; r < 3; r++) {
      int s = 0;
      for (int c = 0; c < 3; c++) s += grid[r][c];
      if (s != row[r]) ok = false;
    }
    for (int c = 0; c < 3; c++) {
      int s = 0;
      for (int r = 0; r < 3; r++) s += grid[r][c];
      if (s != col[c]) ok = false;
    }
    if (ok) {
      for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
          Serial.print(grid[r][c]);
          if (grid[r][c] == 1)
          {
            robot.drawCircle({46 + r * 30, 47.5 + c * 30}, 3, 1800);
          }
          Serial.print(" ");
        }
        Serial.println();
      }
      break;
      Serial.println();
    }
  }
}