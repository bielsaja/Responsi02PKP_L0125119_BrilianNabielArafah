    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    //Bit manip

    #define FLAG_SELESAI        1 << 0  // 0001: Tugas done
    #define FLAG_KELOMPOK       1 << 1  // 0010: Tugas kelompok (bukan individu)
    #define FLAG_BUTUH_PC       1 << 2  // 0100: Harus dikerjakan di PC (tidak bisa di HP)


    typedef enum {
        SANTAI,
        NORMAL,   
        KRITIS      
    } Prioritas;    

    // Struct 1: Detail satu tugas
    typedef struct {
        char *judul;        //Dynamic Memory (Malloc string)
        char *mapel;        //Dynamic Memory (Malloc string))
        Prioritas level;    //Enum
        unsigned char tags; //Bitwise flags
    } Tugas;

    // Struct 2: utamane
    typedef struct {
        Tugas *daftarTugas; // Dynamic Array
        int jumlah;
        int kapasitas;
    } TodoList;

const char* getPrioritasLabel(Prioritas p) {
    switch(p) {
        case KRITIS: return "!!! KRITIS !!!";
        case NORMAL: return "Normal";
        default: return "Santai";
    }
}

void initList(TodoList *list) {
    list->jumlah = 0;
    list->kapasitas = 2;
    list->daftarTugas = (Tugas *)malloc(list->kapasitas * sizeof(Tugas));
}

void tambahTugas(TodoList *list) {
    if (list->jumlah == list->kapasitas) {
        list->kapasitas *= 2;
        list->daftarTugas = (Tugas *)realloc(list->daftarTugas, list->kapasitas * sizeof(Tugas));
        if (list->daftarTugas == NULL) { printf("Memori Penuh!\n"); exit(1); }
    }

    Tugas *t = &list->daftarTugas[list->jumlah];
    char buffer[200];

    printf("\nNama Tugas/Proyek: ");
    fgets(buffer, 200, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
    
    t->judul = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
    strcpy(t->judul, buffer);

    printf("Kategori (misal: Daspro/Script/Game): ");
    fgets(buffer, 200, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
    
    t->mapel = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
    strcpy(t->mapel, buffer);

    printf("Prioritas (0:Santai, 1:Normal, 2:KRITIS!): ");
    int p;
    scanf("%d", &p);
    t->level = (Prioritas)p;

    t->tags = 0;
    char jawab;
    printf("Tugas Kelompok gk? (y/n): ");
    while(getchar() != '\n'); 
    scanf("%c", &jawab);
    if (jawab == 'y' || jawab == 'Y') t->tags |= FLAG_KELOMPOK;

    printf("Wajib pakai PC/Laptop? (y/n): ");
    while(getchar() != '\n');
    scanf("%c", &jawab);
    if (jawab == 'y' || jawab == 'Y') t->tags |= FLAG_BUTUH_PC;

    list->jumlah++;
    printf("Sip saya catat\n");
}

void lihatTugas(const TodoList *list) {
    if (list->jumlah == 0) {
        printf("\ngada tugas king langsung login aj\n");
        return;
    }

    printf("\n");
    printf("|----|--------|----------------------|------------|----------------|----------------|\n");
    printf("| NO | STATUS | JUDUL TUGAS          | KATEGORI   | PRIORITAS      | INFO LAIN      |\n");
    printf("|----|--------|----------------------|------------|----------------|----------------|\n");

    for (int i = 0; i < list->jumlah; i++) {
        Tugas t = list->daftarTugas[i];

        char *statusTeks = (t.tags & FLAG_SELESAI) ? "DONE" : "";
        
        char infoLain[50] = ""; 
        if (t.tags & FLAG_KELOMPOK) strcat(infoLain, "GROUP ");
        if (t.tags & FLAG_BUTUH_PC) strcat(infoLain, "PC-ONLY ");
        if (strlen(infoLain) == 0) {
            strcpy(infoLain, "-"); 
        }

        printf("| %-2d | %-6s | %-20.20s | %-10.10s | %-14s | %-14s |\n", 
               i+1, statusTeks, t.judul, t.mapel, getPrioritasLabel(t.level), infoLain);                   
    }
    printf("|----|--------|----------------------|------------|----------------|----------------|\n");
}

void tandaiSelesai(TodoList *list) {
    lihatTugas(list); // Memanggil fungsi di atasnya
    if (list->jumlah == 0) return;

    int indeks;
    printf("Nomor tugas yang selesai: ");
    scanf("%d", &indeks);
    
    if (indeks > 0 && indeks <= list->jumlah) {
        list->daftarTugas[indeks-1].tags |= FLAG_SELESAI;
        printf("Kelas king kelar satu, lanjut lagi donk.\n");
    }
}

void simpanData(const TodoList *list) {
    FILE *fp = fopen("mytasks.dat", "w"); 
    if (!fp) return;

    fprintf(fp, "%d\n", list->jumlah);
    for (int i = 0; i < list->jumlah; i++) {
        Tugas *t = &list->daftarTugas[i];
        fprintf(fp, "%d %d\n", t->tags, t->level);
        fprintf(fp, "%s\n", t->judul);
        fprintf(fp, "%s\n", t->mapel);
    }
    fclose(fp);
}

void muatData(TodoList *list) {
    FILE *fp = fopen("mytasks.dat", "r");
    if (!fp) return;

    int total;
    fscanf(fp, "%d", &total);
    fgetc(fp); 

    for (int i = 0; i < total; i++) {
        if (list->jumlah == list->kapasitas) {
            list->kapasitas *= 2;
            list->daftarTugas = (Tugas *)realloc(list->daftarTugas, list->kapasitas * sizeof(Tugas));
        }

        Tugas *t = &list->daftarTugas[list->jumlah];
        char buffer[200];
        int tags, level;

        fscanf(fp, "%d %d", &tags, &level);
        t->tags = (unsigned char)tags;
        t->level = (Prioritas)level;
        fgetc(fp);

        fgets(buffer, 200, fp);
        buffer[strcspn(buffer, "\n")] = 0;
        t->judul = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        strcpy(t->judul, buffer);

        fgets(buffer, 200, fp);
        buffer[strcspn(buffer, "\n")] = 0;
        t->mapel = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        strcpy(t->mapel, buffer);

        list->jumlah++;
    }
    fclose(fp);
    printf("Berhasil memuat %d tugas dari sesi sebelumnya.\n", list->jumlah);
}

void hapusSemuaTugas(TodoList *list) {
    char yakin;
    printf("\nYakin ingin hapus literali SEMUA tugas? (y/n): ");
    scanf(" %c", &yakin);
    while(getchar() != '\n');
    
    if (yakin == 'y' || yakin == 'Y') {
        for (int i = 0; i < list->jumlah; i++) {
            free(list->daftarTugas[i].judul);
            free(list->daftarTugas[i].mapel);
        }
        list->jumlah = 0;
        //update file jadi kosong
        FILE *fp = fopen("mytasks.dat", "w");
        if (fp) {
            fprintf(fp, "0\n"); //print 0 tugas
            fclose(fp);
        }
        
        printf("Daftar tugas berhasil dikosongkan (Clear All).\n");
    } else {
        printf("Penghapusan dibatalkan.\n");
    }
}

void bersihkanMemori(TodoList *list) {
    for (int i = 0; i < list->jumlah; i++) {
        free(list->daftarTugas[i].judul);
        free(list->daftarTugas[i].mapel);
    }
    free(list->daftarTugas);
}


    int main() {
        TodoList myTugas;
        initList(&myTugas); //Pass by reference
        
        //Coba muat data lama jika ada
        muatData(&myTugas);

        int menu;
        do {
            printf("\n=== MyFokus: Kita Balas Semester Ini ===\n");
            printf("1. Tambah Tugas/Proyek Baru\n");
            printf("2. Lihat Daftar Tugas\n");
            printf("3. Tandai Tugas Selesai\n");
            printf("4. Hapus Semua Tugas (RESET)\n");
            printf("5. Simpan & Keluar\n");
            printf("Pilihan: ");
            scanf("%d", &menu);
            while(getchar() != '\n'); //Pembersihan buffer

            switch (menu) {
                case 1: tambahTugas(&myTugas); break;
                case 2: lihatTugas(&myTugas); break;
                case 3: tandaiSelesai(&myTugas); break;
                case 4: hapusSemuaTugas(&myTugas); break;
                default: printf("Input salah!\n"); break;
                case 5: 
                    simpanData(&myTugas);
                    bersihkanMemori(&myTugas);
                    printf("Data tersimpan. Semangat ngelmu king!\n");
                    break;
            }
        } while (menu != 5);

        return 0;
    }