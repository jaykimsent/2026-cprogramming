#include <stdio.h>
int main(void){
    int i,j,a,step,num=1,r=0,c=0,k,n;
    int u[26]={0};      /* 컴퓨터 빙고판 중복 배치 체크용 */
    int chk[26]={0};    /* 플레이어 빙고판 기입 여부 체크용 */
    int used[26]={0};   /* 게임 중 이미 불린 숫자 체크용 */
    int my[5][5],com[5][5];
    int sel=1,b1=0,b2=0; /* 선택 숫자, 플레이어 빙고 수(b1), 컴퓨터 빙고 수(b2) */
    int t=0;            /* 0: 플레이어 차례, 1: 컴퓨터 차례 */
    int m1,m2,d1=0,d2=0,d3=0,d4=0;

    /* 기분 입력 및 step 설정 */
    printf("오늘의 기분을 1~5 사이의 숫자로 표현해주세요\n");
    Move:
    scanf("%d",&a);
    if(a<=0){
        printf("기분이 많이 안 좋으신가요...\n");
        printf("그래도 1~5 사이로 골라주세요^^\n");
        goto Move;
    }else if(a>=6){
        printf("기분이 많이 좋으시군요!\n");
        printf("하지만 전 1~5까지만 측정해드릴 수 있어요^^\n");
        goto Move;
    }
    switch(a){
        case 1:
            step=3;
            break;
        case 2:
            step=4;
            break;
        case 3:
            step=6;
            break;
        case 4:
            step=7;
            break;
        case 5:
            step=8;
            break;
    }

    /* 컴퓨터 빙고판 생성 */
    for(r=0;r<5;r++){
        for(c=0;c<5;c++){
            while(u[num]==1){
                num++;
                if(num>25){
                    num=1;
                }
            }
            com[r][c]=num;
            u[num]=1;
            num+=step;
            while(num>25){
                num-=25;
            }
        }
    }

    /* 플레이어 빙고판 설정 */
    printf("5x5 빙고판에 적을 1~25 사이의 숫자를 입력하세요.\n");
    for(i=0;i<=4;i++){
        for(j=0;j<=4;j++){
            printf("\n아직 안 적은 숫자: ");
            for(k=1;k<=25;k++){
                if(chk[k]==0){
                    printf("%d ",k);
                }
            }
            printf("\n(%d행 %d열)에 넣을 숫자: ",i+1,j+1);
            scanf("%d",&n);
            if(n<1||n>25){
                printf("1~25 사이의 숫자만 입력할 수 있습니다. 다시 입력하세요.\n");
                j--;
                continue;
            }
            if(chk[n]==1){
                printf("이미 빙고판에 적은 숫자입니다. 다른 숫자를 입력하세요.\n");
                j--;
                continue;
            }
            my[i][j]=n;
            chk[n]=1;
        }
    }

    while(b1<5&&b2<5){
        /* 플레이어 빙고판 출력 */
        printf("\n=== 플레이어 빙고판 (빙고: %d줄 | 컴퓨터 빙고: %d줄) ===\n",b1,b2);
        for(i=0;i<5;i++){
            for(j=0;j<5;j++){
                if(my[i][j]==0){
                    printf("  #");
                }else{
                    printf("%3d",my[i][j]);
                }
            }
            printf("\n");
        }

        /* 플레이어 숫자 선택 */
        if(t==0){
            while(1){
                printf("\n부르실 숫자(1~25)를 입력하세요: ");
                scanf("%d",&sel);
                if(sel>=1&&sel<=25&&used[sel]==0){
                    used[sel]=1;
                    break;
                }
                printf("이미 불렀거나 1~25 범위를 벗어난 숫자입니다. 다시 입력하세요.\n");
            }
            t=1;
        }else{
            /* 컴퓨터 숫자 선택 */
            int x=(sel*step+r+c+b1*3+1)%25;
            if(x<=0){
                x+=25;
            }
            while(used[x]==1){
                x+=step;
                while(x>25){
                    x-=25;
                }
            }
            sel=x;
            used[sel]=1;
            printf("\n컴퓨터가 [%d]를 불렀습니다!\n",sel);
            t=0;
        }

        /* 양쪽 빙고판에서 불린 숫자 지우기 */
        for(r=0;r<5;r++){
            for(c=0;c<5;c++){
                if(my[r][c]==sel){
                    my[r][c]=0;
                }
                if(com[r][c]==sel){
                    com[r][c]=0;
                }
            }
        }

        /* 빙고 줄 수 계산 */
        b1=0;
        b2=0;

        /* 가로 줄 검사 */
        for(r=0;r<5;r++){
            m1=0;
            m2=0;
            for(c=0;c<5;c++){
                if(my[r][c]==0)
                    m1++;
                if(com[r][c]==0)
                    m2++;
            }
            if(m1==5)
                b1++;
            if(m2==5)
                b2++;
        }

        /* 세로 줄 검사 */
        for(c=0;c<5;c++){
            m1=0;
            m2=0;
            for(r=0;r<5;r++){
                if(my[r][c]==0)
                    m1++;
                if(com[r][c]==0)
                    m2++;
            }
            if(m1==5)
                b1++;
            if(m2==5)
                b2++;
        }

        /* 대각선 두 줄 검사 */
        d1=0;
        d2=0;
        d3=0;
        d4=0;
        for(i=0;i<5;i++){
            if(my[i][i]==0)
                d1++;
            if(my[i][4-i]==0)
                d2++;
            if(com[i][i]==0)
                d3++;
            if(com[i][4-i]==0)
                d4++;
        }
        if(d1==5)
            b1++;
        if(d2==5)
            b1++;
        if(d3==5)
            b2++;
        if(d4==5)
            b2++;
    }

    /* 최종 승패 출력 */
    printf("\n=== 최종 결과 ===\n");
    printf("플레이어 빙고: %d줄 | 컴퓨터 빙고: %d줄\n",b1,b2);
    if(b1>=5&&b2>=5){
        printf("무승부입니다!\n");
    }else if(b1>=5){
        printf("축하합니다! 플레이어가 승리했습니다!\n");
    }else{
        printf("컴퓨터가 먼저 5빙고를 완성해 승리했습니다!\n");
    }
    return 0;
}