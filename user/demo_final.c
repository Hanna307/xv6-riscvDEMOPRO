#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void worker(int id, int prio)
{
    set_priority(prio);
    volatile long x = 0;

    for(int i = 0; i < 8; i++) {
        // TĂNG VÒNG LẶP LÊN 40 TRIỆU để CPU chạy chậm lại, log đỡ bị trôi nhanh
        for(long j = 0; j < 40000000; j++) {
            x++;
        }
        printf("\n[CPU Worker %d] PID: %d | Dang tinh toan nang...\n", id, getpid());
        print_pinfo();
    }
    printf("\n[CPU Worker %d] DA HOAN THANH!\n", id);
    exit(0);
}

void io_worker(int id, int prio)
{
    set_priority(prio); 
    char buf[2]; 

    for(int i = 0; i < 5; i++) {
        printf("\n----------------------------------------------------\n");
        printf("[I/O Task %d | PID %d] DANG NGU... BAM 'ENTER' DE GOI DAY!\n", id, getpid());
        printf("----------------------------------------------------\n");
        
        read(0, buf, 1); // Nằm chờ phím Enter
        
        // Thêm các ký tự đặc biệt và thụt lề để làm nổi bật I/O Boost
        printf("\n\t***************************************************\n");
        printf("\t>>> NGAT BAN PHIM! I/O BOOST KICH HOAT THANH CONG <<<\n");
        printf("\t[I/O Task %d | PID %d] CHIEM QUYEN CPU THANH CONG!\n", id, getpid());
        printf("\t***************************************************\n");
        print_pinfo(); 
        
        volatile long x = 0;
        for(long j = 0; j < 10000000; j++) {
            x++;
        }
    }
    printf("\n[I/O Task %d] DA HOAN THANH!\n", id);
    exit(0);
}

int main(void)
{
    printf("\n======================================================\n");
    printf("   DEMO SCHEDULER: AGING (CHONG DOI) & I/O BOOST\n");
    printf("======================================================\n");

    if(fork() == 0) worker(1, 8);
    if(fork() == 0) worker(2, 6);
    if(fork() == 0) worker(3, 4);
    if(fork() == 0) io_worker(4, 1);

    for(int i = 0; i < 4; i++) wait(0);

    printf("\n==================== KET THUC DEMO ====================\n");
    exit(0);
}
