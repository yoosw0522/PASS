#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

// 보드 출력하는 함수
void printBoard(char board[3][3]) {
    printf("\n  0 1 2\n");  // 열 번호

    int garo, sero;
    for (garo = 0; garo < 3; garo++) {
        printf("%d ", garo);  // 행 번호 출력
        for (sero = 0; sero < 3; sero++) {
            printf("%c ", board[garo][sero]);
        }
        printf("\n");
    }
    printf("\n");
}

// 이긴 사람 있는지 확인하는 함수
// player는 'O' 또는 'X'
int Win(char board[3][3], char player) {

    // 가로줄 3개 확인
    if (board[0][0] == player && board[0][1] == player && board[0][2] == player) return 1;
    if (board[1][0] == player && board[1][1] == player && board[1][2] == player) return 1;
    if (board[2][0] == player && board[2][1] == player && board[2][2] == player) return 1;

    // 세로줄 3개 확인
    if (board[0][0] == player && board[1][0] == player && board[2][0] == player) return 1;
    if (board[0][1] == player && board[1][1] == player && board[2][1] == player) return 1;
    if (board[0][2] == player && board[1][2] == player && board[2][2] == player) return 1;

    // 대각선 2개 확인
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return 1;

    return 0;  // 아무도 안 이겼으면 0 반환
}

// 9칸 다 찼는지 확인 (무승부 체크)
int Draw(char board[3][3]) {
    int garo, sero;
    for (garo = 0; garo < 3; garo++) {
        for (sero = 0; sero < 3; sero++) {
            if (board[garo][sero] == '.') {
                return 0;  // 빈칸 있으면 아직 아님
            }
        }
    }
    return 1;
}

int main() {

    char board[3][3];
    int garo, sero;
    int turn = 0;  // 몇번째 턴인지
    char player;  // 현재 플레이어 O 또는 X

    // 보드 초기화 - 전부 '.'으로 채우기
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            board[i][j] = '.';
        }
    }

    while (1) {

        // 턴이 짝수면 O, 홀수면 X
        if (turn % 2 == 0) {
            player = 'O';
        }
        else {
            player = 'X';
        }

        printBoard(board);
        printf("%c 차례입니다.\n", player);
        printf("행 입력: ");
        scanf("%d", &garo);
        printf("열 입력: ");
        scanf("%d", &sero);

        // 범위 벗어나면 다시 입력
        if (garo < 0 || garo > 2 || sero < 0 || sero > 2) {
            printf("0~2 사이로 입력하세요.\n");
            continue;
        }

        // 이미 놓은 칸이면 다시 입력
        if (board[garo][sero] != '.') {
            printf("이미 놓은 칸입니다.\n");
            continue;
        }

        board[garo][sero] = player;  // 보드에 표시
        turn++;  // 턴 증가

        // 이겼는지 확인
        if (Win(board, player) == 1) {
            printBoard(board);
            printf("%c 승리!\n", player);
            break;
        }

        // 무승부인지 확인
        if (Draw(board) == 1) {
            printBoard(board);
            printf("무승부입니다.\n");
            break;
        }
    }

    return 0;
}