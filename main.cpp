#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#define MAX_STR 100
#define MAX_SARKI 100000

//Tek yönlu baglı liste node'u
//tüm sarkılar kütüphanede burada tutulur.
typedef struct Sarki {
    int id;
    char baslik[MAX_STR];
    char sanatci[MAX_STR];
    char tur[MAX_STR];
    int sure;
    struct Sarki *next;
} Sarki;

// Çift Yönlü dairesel bağlı liste
// Çalma listesinde ileri geri gezinmeyi sağlar.
//Dairesel olduğu için sürekli ilerle dersek listeyi baştan çalmaya başlar
typedef struct CalmaListesiNode {
    Sarki *sarki;
    struct CalmaListesiNode *next;
    struct CalmaListesiNode *prev;
} CalmaListesiNode;


//Stack node'u
// Son dinlenen şarkılar LIFO mantığıyla tutulur
typedef struct SonDinlenenNode {
    Sarki *sarki;
    struct SonDinlenenNode *next;
} SonDinlenenNode;


//Queue(kuyruk) node'u
//Kullanıcının yaptığı aramalar FİFO mantığıyla saklanır.
typedef struct AramaNode {
    char sorgu[MAX_STR];
    struct AramaNode *next;
} AramaNode;

// ID Agacı node
//Her node bir sarkıyı ID bilgisine göre temsil eder
typedef struct IDAgaciNode {
    int id;
    Sarki *sarki;
    struct IDAgaciNode *left;
    struct IDAgaciNode *right;
} IDAgaciNode;


static Sarki *kutuphaneHead = NULL;             // Tüm şarkıların tutulduğu ana bağlı listenin başlangıç noktası
static CalmaListesiNode *calmaListesiHead = NULL; // Çift yönlü dairesel çalma listesinin giriş düğümü
static SonDinlenenNode *SonDinlenenTop = NULL; // LIFO mantığıyla çalışan dinleme geçmişi yığını
static AramaNode *aramaGecmisiFront = NULL;       // Arama geçmişi kuyruğunun başı (İlk yapılan arama)
static AramaNode *aramaGecmisiRear = NULL;        // Arama geçmişi kuyruğunun sonu (Son yapılan arama)
static IDAgaciNode *idAgaciRoot = NULL;           // ID tabanlı hızlı erişim sağlayan İkili Arama Ağacı'nın kökü
static CalmaListesiNode *simdikiSarkiNode = NULL; // Çalma listesinde o an aktif olan/çalan şarkıyı işaret eden düğüm


//ID ve şarki bilgisini tutan yeni bir agaç node'u oluşturur
IDAgaciNode *idAgaciNodeOlustur(Sarki *sarki) {
    IDAgaciNode *node = (IDAgaciNode *) malloc(sizeof(IDAgaciNode));
    node->id = sarki->id;
    node->sarki = sarki;
    node->left = NULL;
    node->right = NULL;
    return node;
}


//Şarkıyı ID bilgisine göre BST ye ekler
IDAgaciNode *idAgacinaEkle(IDAgaciNode *kok, Sarki *sarki) {
    if (kok == NULL) {
        return idAgaciNodeOlustur(sarki);
    }

    if (sarki->id < kok->id) {
        kok->left = idAgacinaEkle(kok->left, sarki);
    } else if (sarki->id > kok->id) {
        kok->right = idAgacinaEkle(kok->right, sarki);
    }

    return kok;
}


// Verilen ID ye sahip şarkıyı BST üzerinde arar
Sarki* idAgacindaSarkiAra(IDAgaciNode *kok, int id) {
    if (kok == NULL) {
        return NULL;
    }

    if (id == kok->id) {
        return kok->sarki;
    }

    if (id < kok->id) {
        return idAgacindaSarkiAra(kok->left, id);
    }

    return idAgacindaSarkiAra(kok->right, id);
}

// BST üzerinde kullanıcının girdiği ID ye ait şarkıyı gösterir
void idIleSarkiBulMenusu(void) {
    int id;
    Sarki *sarki;

    if (idAgaciRoot == NULL) {
        printf("\nID agaci bos.\n");
        return;
    }

    printf("\nAranacak sarki ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Gecersiz ID.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    sarki = idAgacindaSarkiAra(idAgaciRoot, id);
    if (sarki == NULL) {
        printf("Bu ID ile sarki bulunamadi.\n");
        return;
    }

    printf("\n--- ID'ye Gore Arama Sonucu ---\n");
    printf("ID: %d | %s - %s | Tur: %s | Sure: %d sn\n",
           sarki->id, sarki->sanatci, sarki->baslik, sarki->tur, sarki->sure);
}


// Verilen ID ye sahip şarkıyı linked list içinde arar
Sarki *linkedListteIdIleSarkiBul(int id) {
    Sarki *temp = kutuphaneHead;

    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }

    return NULL;
}

// Linked list üzerinde kullanıcının girdiği Id ye ait şarkıyı gösterir
void linkedListteIdIleSarkiBulMenusu(void) {
    int id;
    Sarki *sarki;

    if (kutuphaneHead == NULL) {
        printf("\nKutuphane bos.\n");
        return;
    }

    printf("\nAranacak sarki ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Gecersiz ID.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    sarki = linkedListteIdIleSarkiBul(id);
    if (sarki == NULL) {
        printf("Bu ID ile sarki bulunamadi.\n");
        return;
    }

    printf("\n--- Linked List ile ID Arama Sonucu ---\n");
    printf("ID: %d | %s - %s | Tur: %s | Sure: %d sn\n",
           sarki->id, sarki->sanatci, sarki->baslik, sarki->tur, sarki->sure);
}

//Silinecek şarkı ağaçta bulunuyorsa uygun node'u kaldırır
IDAgaciNode *idAgacindanSarkiSil(IDAgaciNode *kok, int id) {
    if (kok == NULL) {
        return NULL;
    }

    if (id < kok->id) {
        kok->left = idAgacindanSarkiSil(kok->left, id);
        return kok;
    }
    if (id > kok->id) {
        kok->right = idAgacindanSarkiSil(kok->right, id);
        return kok;
    }

    if (kok->left == NULL) {
        IDAgaciNode *temp = kok->right;
        free(kok);
        return temp;
    }

    if (kok->right == NULL) {
        IDAgaciNode *temp = kok->left;
        free(kok);
        return temp;
    }

    IDAgaciNode *ebeveyn = kok;
    IDAgaciNode *yerineGecen = kok->right;
    while (yerineGecen->left != NULL) {
        ebeveyn = yerineGecen;
        yerineGecen = yerineGecen->left;
    }

    kok->id = yerineGecen->id;
    kok->sarki = yerineGecen->sarki;

    if (ebeveyn == kok) {
        ebeveyn->right = idAgacindanSarkiSil(ebeveyn->right, yerineGecen->id);
    } else {
        ebeveyn->left = idAgacindanSarkiSil(ebeveyn->left, yerineGecen->id);
    }

    return kok;
}


//Tüm ID agacı nodelarını bellekten temizler
void idAgaciniBosalt(IDAgaciNode *kok) {
    if (kok == NULL) {
        return;
    }

    idAgaciniBosalt(kok->left);
    idAgaciniBosalt(kok->right);
    free(kok);
}

//Kullanılmayan bir 6 haneli rastgale ID üretir
int rastgeleSarkiIdUret(void) {
    int yeniId;

    do {
        yeniId = 100000 + rand() % 900000;
    } while (idAgacindaSarkiAra(idAgaciRoot, yeniId) != NULL);

    return yeniId;
}

//Yeni bir şarkı node' u oluşturur ve temel alanlarını doldurur
Sarki *sarkiOlustur(const char *baslik, const char *sanatci, const char *tur, int sure) {
    Sarki *sarki = (Sarki *) malloc(sizeof(Sarki));
    sarki->id = rastgeleSarkiIdUret();
    strncpy(sarki->baslik, baslik, MAX_STR - 1);
    strncpy(sarki->sanatci, sanatci, MAX_STR - 1);
    strncpy(sarki->tur, tur, MAX_STR - 1);
    sarki->baslik[MAX_STR - 1] = '\0';
    sarki->sanatci[MAX_STR - 1] = '\0';
    sarki->tur[MAX_STR - 1] = '\0';
    sarki->sure = sure;
    sarki->next = NULL;
    return sarki;
}

// Şarkıyı kütüphane bağlı listesinin sonuna ekler
void kutuphaneyeSarkiEkle(const char *baslik, const char *sanatci, const char *tur, int sure) {
    Sarki *sarki = sarkiOlustur(baslik, sanatci, tur, sure);
    if (kutuphaneHead == NULL) {
        kutuphaneHead = sarki;
        idAgaciRoot = idAgacinaEkle(idAgaciRoot, sarki);
        return;
    }

    Sarki *temp = kutuphaneHead;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = sarki;
    idAgaciRoot = idAgacinaEkle(idAgaciRoot, sarki);
}

// Tüm Şarkıları Id bilgisiyle birlikte ekrana yazdırır
void kutuphaneyiListele(void) {
    Sarki *temp = kutuphaneHead;
    if (temp == NULL) {
        printf("\nKutuphane bos.\n");
        return;
    }

    printf("\n--- Muzik Kutuphanesi ---\n");
    while (temp != NULL) {
        printf("ID: %d | %s - %s | Tur: %s | Sure: %d sn\n",
               temp->id, temp->sanatci, temp->baslik, temp->tur, temp->sure);
        temp = temp->next;
    }
}

// Çalınan şarkıyı stack yapısına ekleyerek son dinkenenkeri kaydeder.
void sonDinlenenlereEkle(Sarki *sarki) {
    SonDinlenenNode *node = (SonDinlenenNode *) malloc(sizeof(SonDinlenenNode));
    if (node == NULL) {
        printf("Bellek ayirma hatasi.\n");
        exit(EXIT_FAILURE);
    }

    node->sarki = sarki;
    node->next = SonDinlenenTop;
    SonDinlenenTop = node;
}

// Stack üzerinde son dinlenen şarkıları sırayla gösterir
void sonDinlenenleriGoster(void) {
    SonDinlenenNode *temp = SonDinlenenTop;
    if (temp == NULL) {
        printf("\nSon dinlenenler bos.\n");
        return;
    }

    printf("\n--- Son Dinlenenler (Stack) ---\n");
    while (temp != NULL) {
        printf("%s - %s\n", temp->sarki->sanatci, temp->sarki->baslik);
        temp = temp->next;
    }
}

//Yapılan aramayı kuyruğun sonuna ekler
void aramaGecmisineEkle(const char *sorgu) {
    AramaNode *node = (AramaNode *) malloc(sizeof(AramaNode));
    strncpy(node->sorgu, sorgu, MAX_STR - 1);
    node->sorgu[MAX_STR - 1] = '\0';
    node->next = NULL;

    if (aramaGecmisiRear == NULL) {
        aramaGecmisiFront = node;
        aramaGecmisiRear = node;
    } else {
        aramaGecmisiRear->next = node;
        aramaGecmisiRear = node;
    }
}

//Kuyruktaki arama geçmişini ilk aramadan son aramaya doğru yazdirir
void aramaGecmisiniGoster(void) {
    AramaNode *temp = aramaGecmisiFront;
    if (temp == NULL) {
        printf("\nArama gecmisi bos.\n");
        return;
    }

    printf("\n--- Arama Gecmisi (Queue) ---\n");
    while (temp != NULL) {
        printf("%s\n", temp->sorgu);
        temp = temp->next;
    }
}

//Şarkıyı çift yönlü dairesel çalma listesine ekler
void calmaListesineSarkiEkle(Sarki *sarki) {
    CalmaListesiNode *node = (CalmaListesiNode *) malloc(sizeof(CalmaListesiNode));
    node->sarki = sarki;
    if (calmaListesiHead == NULL) {
        node->next = node;
        node->prev = node;
        calmaListesiHead = node;
        simdikiSarkiNode = node;
        return;
    }

    CalmaListesiNode *tail = calmaListesiHead->prev;
    node->next = calmaListesiHead;
    node->prev = tail;
    tail->next = node;
    calmaListesiHead->prev = node;
}
//Verilen ID'ye sahip sarkiyi calma listesinden siler.
void calmaListesindenSarkiSil(int id) {
    CalmaListesiNode *temp;
    CalmaListesiNode *nextNode;

    if (calmaListesiHead == NULL) {
        return;
    }

    temp = calmaListesiHead;
    do {
        nextNode = temp->next;

        if (temp->sarki->id == id) {
            if (temp->next == temp) {
                free(temp);
                calmaListesiHead = NULL;
                simdikiSarkiNode = NULL;
                return;
            }

            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;

            if (temp == calmaListesiHead) {
                calmaListesiHead = temp->next;
            }

            if (temp == simdikiSarkiNode) {
                simdikiSarkiNode = temp->next;
            }

            free(temp);
        }

        temp = nextNode;
    } while (calmaListesiHead != NULL && temp != calmaListesiHead);
}
// Şimdi ki anda aktif olan şarkısının blgisini ekranda gösterir
void simdikiSarkiyiGoster(void) {
    if (simdikiSarkiNode == NULL) {
        printf("\nSu an calan bir sarki yok.\n");
        return;
    }

    printf("\nSu an calan: %s - %s | Tur: %s | Sure: %d sn\n",
           simdikiSarkiNode->sarki->sanatci,
           simdikiSarkiNode->sarki->baslik,
           simdikiSarkiNode->sarki->tur,
           simdikiSarkiNode->sarki->sure);
}

//Çalma listesindeki tüm şarkıları dairesel yapıda dolaşarak ekrana yazar
void calmaListesiniGoster(void) {
    if (calmaListesiHead == NULL) {
        printf("\nCalma listesi bos.\n");
        return;
    }

    printf("\n--- Calma Listesi (Cift Yonlu Dairesel Liste) ---\n");
    CalmaListesiNode *temp = calmaListesiHead;
    do {
        printf("%d | %s - %s\n", temp->sarki->id, temp->sarki->sanatci, temp->sarki->baslik);
        temp = temp->next;
    } while (temp != calmaListesiHead);
}

//Kullanıcı çalma listesinden bir şarkı seçip onu aktif şarkı yapar
void secilenSarkiyiCal(void) {
    int id;

    if (calmaListesiHead == NULL) {
        printf("\nCalma listesi bos.\n");
        return;
    }

    printf("\nCalmak istedigin sarkiyi secmek icin calma listesi asagidadir:\n");
    calmaListesiniGoster();

    printf("\nCalinacak sarki ID: ");
    // HATA DÜZELTİLDİ: Format belirleyici %d yapıldı
    if (scanf("%d", &id) != 1) {
        printf("Gecersiz ID formatı.\n");
        while(getchar() != '\n'); // Yanlış girişi temizle
        return;
    }
    while(getchar() != '\n'); // Tamponda kalan \n karakterini temizle

    CalmaListesiNode *temp = calmaListesiHead;

    // Dairesel liste kontrolü
    do {
        if (temp->sarki->id == id) {
            simdikiSarkiNode = temp;
            sonDinlenenlereEkle(simdikiSarkiNode->sarki);
            printf("\nCalma baslatildi: %s - %s\n",
                   simdikiSarkiNode->sarki->sanatci,
                   simdikiSarkiNode->sarki->baslik);
            return;
        }
        temp = temp->next;
    } while (temp != NULL && temp != calmaListesiHead); // Daha güvenli kontrol

    printf("Bu ID (%d) ile calma listesinde sarki bulunamadi.\n", id);
}

// Aktif şarkıyı bir sonraki node a taşır ve son dinlenenlere ekler
void sonrakiSarkiyiCal(void) {
    if (simdikiSarkiNode == NULL) {
        printf("\nCalma listesi bos.\n");
        return;
    }

    simdikiSarkiNode = simdikiSarkiNode->next;
    printf("\nSimdi caliyor: %s - %s\n",
           simdikiSarkiNode->sarki->sanatci, simdikiSarkiNode->sarki->baslik);
    sonDinlenenlereEkle(simdikiSarkiNode->sarki);
}
// Aktif şarkıyı bir önceki node a taşır ve son dinlenenlere ekler
void oncekiSarkiyiCal(void) {
    if (simdikiSarkiNode == NULL) {
        printf("\nCalma listesi bos.\n");
        return;
    }

    simdikiSarkiNode = simdikiSarkiNode->prev;
    printf("\nOnceki sarki: %s - %s\n",
           simdikiSarkiNode->sarki->sanatci, simdikiSarkiNode->sarki->baslik);
    sonDinlenenlereEkle(simdikiSarkiNode->sarki);
}

//Başlık ve sanatçı alanında eşleşen şarkıları arar ve sorguyu kuyruğa kaydeder
void sarkiAra(void) {
    char sorgu[MAX_STR];
    int bulundu = 0;
    Sarki *temp = kutuphaneHead;


    printf("\nAranacak baslik veya sanatci: ");


    scanf(" %[^\n]s", sorgu);


    aramaGecmisineEkle(sorgu);

    printf("\n--- Arama Sonuclari ---\n");


    while (temp != NULL) {

        if (strstr(temp->baslik, sorgu) != NULL || strstr(temp->sanatci, sorgu) != NULL) {
            printf("%d | %s - %s | %s\n",
                   temp->id, temp->sanatci, temp->baslik, temp->tur);
            bulundu = 1;
        }

        temp = temp->next;
    }

    if (!bulundu) {
        printf("Eslesen sarki bulunamadi.\n");
    }
}

//Verilen ID'ye göre şarkıyı kütüphane listesinden çıkarır
void kutuphanedenSarkiSil(int id) {
    Sarki *temp = kutuphaneHead;
    Sarki *previous = NULL;

    while (temp != NULL && temp->id != id) {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nSilinecek ID bulunamadi.\n");
        return;
    }

    if (previous == NULL) {
        kutuphaneHead = temp->next;
    } else {
        previous->next = temp->next;
    }

    idAgaciRoot = idAgacindanSarkiSil(idAgaciRoot, temp->id);
    free(temp);
    printf("\nSarki kutuphaneden silindi.\n");
}
//Yeni şarkı ekleme işlemini kullanıcıdan alınan bilgilerle yapar
void sarkiEkleMenusu(void) {
    char baslik[MAX_STR];
    char sanatci[MAX_STR];
    char tur[MAX_STR];
    int sure;

    // 1. Şarkı Adı Okuma
    printf("\nSarki adi: ");
    scanf(" %[^\n]s", baslik);

    // 2. Sanatçı Okuma
    printf("Sanatci: ");
    scanf(" %[^\n]s", sanatci);

    // 3. Tür Okuma
    printf("Tur: ");
    scanf(" %[^\n]s", tur);

    // 4. Süre Okuma
    printf("Sure (saniye): ");
    if (scanf("%d", &sure) != 1) {
        printf("Gecersiz sure.\n");
        // Hatalı girişte tamponu temizle (Sayı yerine harf girilirse)
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    // 5. Ekleme İşlemi
    kutuphaneyeSarkiEkle(baslik, sanatci, tur, sure);
    printf("Sarki kutuphaneye eklendi.\n");
}

//Kullanıcının sectiği ID ile şarkıyı çalma listesine ekler
void calmaListesineEkleMenusu(void) {
    int id;
    if (kutuphaneHead == NULL) {
        printf("\nKutuphane bos oldugu icin calma listesine sarki eklenemez.\n");
        return;
    }

    printf("\nCalma listesine eklemek icin asagidaki sarkilardan bir ID secin:\n");
    kutuphaneyiListele();
    printf("\nCalma listesine eklenecek sarki ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Gecersiz ID.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    Sarki *sarki = idAgacindaSarkiAra(idAgaciRoot, id);
    if (sarki == NULL) {
        printf("Bu ID ile sarki bulunamadi.\n");
        return;
    }

    calmaListesineSarkiEkle(sarki);
    printf("Sarki calma listesine eklendi.\n");
}

//Silinecek şarkı ID bilgisini alıp kütüphaneden siler
void sarkiSilMenusu(void) {
    int id;
    printf("\nSilinecek sarki ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Gecersiz ID.\n");
        while (getchar() != '\n');
        return;
    }
    getchar();
    kutuphanedenSarkiSil(id);
    calmaListesindenSarkiSil(id);
}

// Ana menüyü ve varsa aktif şarkıyı ekranda gösterir
void menuyuYazdir(void) {
    printf("\n==== Muzik Kutuphanesi Yonetimi ====\n");
    if (simdikiSarkiNode != NULL) {
        printf("Su an calan: %s - %s\n",
               simdikiSarkiNode->sarki->sanatci,
               simdikiSarkiNode->sarki->baslik);
    } else {
        printf("Su an calan: Yok\n");
    }
    printf("1. Kutuphaneyi listele\n");
    printf("2. Yeni sarki ekle\n");
    printf("3. Kutuphanede sarki ara\n");
    printf("4. Calma listesini goster\n");
    printf("5. Calma listesine sarki ekle\n");
    printf("6. Secili bir sarkiyi cal\n");
    printf("7. Sonraki sarkiyi cal\n");
    printf("8. Onceki sarkiyi cal\n");
    printf("9. Su an calan sarkiyi goster\n");
    printf("10. Son dinlenenleri goster\n");
    printf("11. Arama gecmisini goster\n");
    printf("12. ID ile sarki bul (BST)\n");
    printf("13. ID ile sarki bul (Linked List)\n");
    printf("14. Sarki sil\n");
    printf("0. Cikis\n");
    printf("Seciminiz: ");
}

//Program kapanırken dairesel çalma listesinin belleğini serbest bırakır
void calmaListesiniBosalt(void) {
    if (calmaListesiHead == NULL) return;
    CalmaListesiNode *temp = calmaListesiHead->next;
    while (temp != calmaListesiHead) {
        CalmaListesiNode *next = temp->next;
        free(temp);
        temp = next;
    }
    free(calmaListesiHead);
    calmaListesiHead = NULL;
}

//Son dinlenenler stack yapısındaki tüm düğümleri temizler
void sonDinlenenleriBosalt(void) {
    while (SonDinlenenTop != NULL) {
        SonDinlenenNode *temp = SonDinlenenTop;
        SonDinlenenTop = SonDinlenenTop->next;
        free(temp);
    }
}

//Arama geçmişi kuyruğundaki tüm düğümleri temizler
void aramaGecmisiniBosalt(void) {
    while (aramaGecmisiFront != NULL) {
        AramaNode *temp = aramaGecmisiFront;
        aramaGecmisiFront = aramaGecmisiFront->next;
        free(temp);
    }
    aramaGecmisiRear = NULL;
}

//Kütüphanedeki tek yönlü bağlı listeyi tamamen serbest bırakır
void kutuphaneyiBosalt(void) {
    while (kutuphaneHead != NULL) {
        Sarki *temp = kutuphaneHead;
        kutuphaneHead = kutuphaneHead->next;
        free(temp);
    }
}

//Program ilk açıldığında örnek veri oluşması için hazır şarkılar ekler
void ornekVerileriYukle(void) {
    kutuphaneyeSarkiEkle("Her Seyi Yak", "Duman", "Rock", 354);
    kutuphaneyeSarkiEkle("Kucuk Bir Yol", "Hadise", "Pop", 294);
    kutuphaneyeSarkiEkle("Shape of You", "Ed Sheeran", "Pop", 233);
    kutuphaneyeSarkiEkle("Heartless", "Kanye West", "Rap", 326);
    kutuphaneyeSarkiEkle("Billie Jean", "Michael Jackson", "Pop", 354);
    kutuphaneyeSarkiEkle("Enter Sandman", "Metallica", "Metal", 354);
}

// Otomatik test verisi oluşturur
void otomatikSarkiYukle(int adet) {
    char baslik[MAX_STR];
    char sanatci[MAX_STR];
    char tur[MAX_STR] = "TestTuru";

    for (int i = 0; i < adet; i++) {
        sprintf(baslik, "Sarki-%d", i);
        sprintf(sanatci, "Sanatci-%d", i);
        kutuphaneyeSarkiEkle(baslik, sanatci, tur, 180 + (rand() % 120));
    }
    printf("%d adet test sarkisi basariyla yuklendi.\n", adet);
}
//100,1000 ve 10000 adetlik test verileri oluşturur ve bu verilerle BTS ve Linkedlist performans karşılaştırması yapar.
void performansAnaliziYap() {
    int testMiktarlari[] = {100, 1000, 10000};
    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency); // İşlemci frekansını al

    for (int i = 0; i < 3; i++) {
        int miktar = testMiktarlari[i];
        otomatikSarkiYukle(miktar);

        // Rastgele ID seçme
        int rastgeleSira = rand() % miktar;
        Sarki *temp = kutuphaneHead;
        for (int j = 0; j < rastgeleSira && temp->next != NULL; j++) {
            temp = temp->next;
        }
        int arananId = temp->id;

        // --- Linked List Nanosaniye Ölçümü ---
        QueryPerformanceCounter(&start);
        linkedListteIdIleSarkiBul(arananId);
        QueryPerformanceCounter(&end);
        double sureLL_ns = (double)(end.QuadPart - start.QuadPart) * 1000000000.0 / frequency.QuadPart;

        // --- BST Nanosaniye Ölçümü ---
        QueryPerformanceCounter(&start);
        idAgacindaSarkiAra(idAgaciRoot, arananId);
        QueryPerformanceCounter(&end);
        double sureBST_ns = (double)(end.QuadPart - start.QuadPart) * 1000000000.0 / frequency.QuadPart;

        printf("Veri: %d | Aranan ID: %d\n", miktar, arananId);
        printf("Linked List: %.2f ns | BST: %.2f ns\n", sureLL_ns, sureBST_ns);
        printf("---------------------------------------\n");

        // Temizlik
        kutuphaneyiBosalt();
        idAgaciniBosalt(idAgaciRoot);
        idAgaciRoot = NULL;
        kutuphaneHead = NULL;
    }
}

//Main Fonksiyonu: Verileri yükler, menüyü çalıştırır ve çıkışta belleği temizler
int main(void) {
    int secim;
    srand(time(NULL));

    performansAnaliziYap();
    ornekVerileriYukle();
    do {
        menuyuYazdir();
        if (scanf("%d", &secim) != 1) {
            printf("Gecersiz secim.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();

        switch (secim) {
            case 1:
                kutuphaneyiListele();
                break;
            case 2:
                sarkiEkleMenusu();
                break;
            case 3:
                sarkiAra();
                break;
            case 4:
                calmaListesiniGoster();
                break;
            case 5:
                calmaListesineEkleMenusu();
                break;
            case 6:
                secilenSarkiyiCal();
                break;
            case 7:
                sonrakiSarkiyiCal();
                break;
            case 8:
                oncekiSarkiyiCal();
                break;
            case 9:
                simdikiSarkiyiGoster();
                break;
            case 10:
                sonDinlenenleriGoster();
                break;
            case 11:
                aramaGecmisiniGoster();
                break;
            case 12:
                idIleSarkiBulMenusu();
                break;
            case 13:
                linkedListteIdIleSarkiBulMenusu();
                break;
            case 14:
                sarkiSilMenusu();
                break;
            case 0:
                printf("Program sonlandiriliyor.\n");
                break;
            default:
                printf("Menu disi secim yaptiniz.\n");
        }
    } while (secim != 0);

    calmaListesiniBosalt();
    sonDinlenenleriBosalt();
    aramaGecmisiniBosalt();
    idAgaciniBosalt(idAgaciRoot);
    kutuphaneyiBosalt();
    return 0;
}
