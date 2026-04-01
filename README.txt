可以這樣讀取要翻開的照片

if (is_flipped[row][col] == 1) {
    // 狀態是 1，代表翻開了！去查 board 陣列看這格的數字是多少
    int piece = board[row][col];

    // 例如 piece 是 1，piece_images[1] 就是 "red_general.jpg"
    if (piece >= 1 && piece <= 14) {
        readimagefile((char*)piece_images[piece], left, top, right, bottom);
    }
}