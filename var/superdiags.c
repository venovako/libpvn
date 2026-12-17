static void superdiags()
{
  char **cb = pvn_char_buf_new(17, 17);
  if (!cb)
    return;
  for (size_t r = 0u; r < 17u; r += 2u) {
    for (size_t c = 0u; c < 17u; c += 2u)
      cb[r][c] = '+';
    for (size_t c = 1u; c < 16u; c += 2u)
      cb[r][c] = '-';
  }
  for (size_t c = 0u; c < 17u; c += 2u)
    for (size_t r = 1u; r < 16u; r += 2u)
      cb[r][c] = '|';
  for (size_t r = 1u; r < 16u; r += 2u)
    cb[r][r] = '0';
  for (size_t r = 1u; r < 14u; r += 2u)
    cb[r][r + 2u] = '1';
  for (size_t r = 1u; r < 12u; r += 2u)
    cb[r][r + 4u] = '2';
  for (size_t r = 1u; r < 10u; r += 2u)
    cb[r][r + 6u] = '3';
  for (size_t r = 1u; r < 8u; r += 2u)
    cb[r][r + 8u] = '4';
  for (size_t r = 1u; r < 6u; r += 2u)
    cb[r][r + 10u] = '5';
  for (size_t r = 1u; r < 4u; r += 2u)
    cb[r][r + 12u] = '6';
  cb[1][15] = '7';
  pvn_char_buf_print(stdout, cb);
  pvn_char_buf_del(cb);
}
