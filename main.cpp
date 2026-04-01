#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    const char* piece_images[15] = {
        "",                     // 0: 空白 (不使用)
        "red_general.jpg",      // 1: 帥
        "red_advisor.jpg",      // 2: 仕
        "red_elephant.jpg",     // 3: 相
        "red_chariot.jpg",      // 4: 俥
        "red_horse.jpg",        // 5: 傌
        "red_cannon.jpg",       // 6: 炮
        "red_soldier.jpg",      // 7: 兵
        "black_general.jpg",    // 8: 將
        "black_advisor.jpg",    // 9: 士
        "black_elephant.jpg",   // 10: 象
        "black_chariot.jpg",    // 11: 車
        "black_horse.jpg",      // 12: 馬
        "black_cannon.jpg",     // 13: 炮
        "black_soldier.jpg"     // 14: 卒
    };

    /*
    紅軍 (1~7)：1=帥, 2=仕, 3=相, 4=俥, 5=傌, 6=炮, 7=兵
    黑軍 (8~14)：8=將, 9=士, 10=象, 11=車, 12=馬, 13=炮, 14=卒
    */
    int deck[32] = {
        1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 7, 7, 7,             // 16顆紅棋
        8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14, 14, 14, 14, 14 // 16顆黑棋
    };

    // 洗牌 -------------------
    srand(time(NULL)); // 根據當前時間設定亂數種子
    for (int i = 0; i < 32; i++) {
        int r = rand() % 32; // 產生 0~31 的隨機位置
        // 交換陣列中的兩張牌
        int temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }


    //配置隨機位置
    int board[4][8];        // 記錄每一格【真實身分是什麼棋子】
    int is_flipped[4][8];   // 記錄每一格【翻開了沒】 (0=背面, 1=正面)

    int index = 0;
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 8; col++) {
            board[row][col] = deck[index]; // 把洗好的牌發進格子裡
            is_flipped[row][col] = 0;      // 遊戲剛開始，全部預設為 0 (背面)
            index++;
        }
    }


    //680*440 window
    initwindow(680, 440, "Group Project");

    int start_x = 100, start_y = 100; // 棋盤左上角的起點座標
    int cell_size = 60;               // 每一格的大小
    int gap = 2;                     // 格子之間的間距設定為 2px

    //4x8格
    int row, col;
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 8; col++) {
            // 計算每一格的座標 (包含 cell_size 和 gap)
            int left = start_x + (col * (cell_size + gap));
            int top = start_y + (row * (cell_size + gap));
            int right = left + cell_size;
            int bottom = top + cell_size;

            // 畫格子外框
            rectangle(left, top, right, bottom);
            // 畫背面
            readimagefile("back.jpg", left, top, right, bottom);
            }
    }
    printf("for debug window\n");

    //stop run 方便觀看，可以拿掉看看
    //我把getch();先拿掉，不然需按鍵盤才能繼續

    int player=1;//1->換玩家行動，0->換電腦行動
    srand(time(NULL));
    player=rand()%2;//隨機選擇電腦or玩家先
    //player滑鼠點擊
    while (1) {
        if(player==1)
        {
                //檢查是否有滑鼠左鍵點擊
            while(ismouseclick(WM_LBUTTONDOWN)) {
                int mx, my;
                getmouseclick(WM_LBUTTONDOWN, mx, my); //取得滑鼠點擊的座標

                clearmouseclick(WM_LBUTTONDOWN);

                //計算滑鼠點擊相對棋盤的座標
                int relX = mx - start_x;
                int relY = my - start_y;

                //換算成陣列索引
                int c = relX / (cell_size + gap);
                int r = relY / (cell_size + gap);

                //檢查是否在 4x8 範圍內
                if (r >= 0 && r < 4 && c >= 0 && c < 8) {
                    //檢查是否點在格子內（避開格子間距gap）
                    int cellLeft = c * (cell_size + gap);
                    int cellTop = r * (cell_size + gap);

                    if (relX >= cellLeft && relX <= cellLeft + cell_size &&
                        relY >= cellTop && relY <= cellTop + cell_size) {

                        //如果這顆還沒翻開，就把它翻開
                        if (is_flipped[r][c] == 0) {
                            is_flipped[r][c] = 1;

                            //計算該格子的畫面座標
                            int left = start_x + cellLeft;
                            int top = start_y + cellTop;
                            int right = left + cell_size;
                            int bottom = top + cell_size;

                            //根據 board[r][c] 的編號，從 piece_images 找對應圖片
                            int piece_type = board[r][c];
                            readimagefile(piece_images[piece_type], left, top, right, bottom);

                        }
                    }
                }
                player=0;
            }

        }

        if(player==0){
            player=1;
            int r=rand()%4;
            int c=rand()%8;
            while(is_flipped[r][c]==1){
                r=rand()%4;
                c=rand()%8;
            }
            int cellLeft = c * (cell_size + gap);
            int cellTop = r * (cell_size + gap);
            if(is_flipped[r][c]==0){
                is_flipped[r][c]=1;
                //計算該格子的畫面座標
                int left = start_x + cellLeft;
                int top = start_y + cellTop;
                int right = left + cell_size;
                int bottom = top + cell_size;
                int piece_type = board[r][c];
                readimagefile(piece_images[piece_type], left, top, right, bottom);
            }
        }

    }

    //為了不讓程式卡死，給 CPU 一點休息時間
    delay(10);

    //電腦隨機選擇未翻開的棋子並翻開
    return 0;
}


