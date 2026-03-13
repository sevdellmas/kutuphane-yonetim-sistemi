#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KITAP 500
#define MAX_KULLANICI 100

struct kitap {
    int id;
    char kitapAd[50];
    char yazarAd[50];
    int durum; // 1: mevcut, 0: ödünç alınmış
    char oduncAlanKullanici[50];
};

struct kullanici {
    char kullaniciAdi[50];
    int kullaniciSifre;
    int oduncKitapId;
};

// Global değişkenler
struct kitap kitaplar[MAX_KITAP];
struct kullanici kullanicilar[MAX_KULLANICI];
int kitapSayac = 0;
int kullaniciSayac = 0;

// admin fonksiyonları
void admin_panel();
void kitap_ekle();
void kitap_sil();
void kitap_listele();
void kullanici_ekle();
void kullanici_sil();
void kullanici_listele();

//kullanıcı fonksiyonları
void kullanici_panel(char kullaniciAdi[]);
void kitap_ara();
void kitap_odunc_al(char kullaniciAdi[]);
void kitap_iade_et(char kullaniciAdi[]);
void odunc_kitaplari_goster(char kullaniciAdi[]);

//sistem fonksiyonları
void kitaplari_dosyadan_oku();
void kullanicilari_dosyadan_oku();
void kitaplari_dosyaya_yaz();
void kullanicilari_dosyaya_yaz();
int kitap_id_ara(int id);

int main(){
    // Dosyalardan verileri oku
    kullanicilari_dosyadan_oku();
    kitaplari_dosyadan_oku();

    int secim;
    char kullaniciAdi[50];
    int sifre;
    const char adminSifre[] = "admin54";

    do {
        printf("\n*** KUTUPHANE YONETIM SISTEMI ***\n");
        printf("1. Admin Girisi\n");
        printf("2. Kullanici Girisi\n");
        printf("3. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);
        getchar();

        switch(secim) {
            case 1: {
                char girilenSifre[50];
                printf("Admin sifresi: ");
                fgets(girilenSifre, 50, stdin);
                girilenSifre[strcspn(girilenSifre, "\n")] = '\0';
                
                if(strcmp(girilenSifre, adminSifre) == 0) {
                    admin_panel();
                } else {
                    printf("Hatali sifre!\n");
                }
                break;
            }
            case 2: {
                printf("Kullanici adi: ");
                fgets(kullaniciAdi, 50, stdin);
                kullaniciAdi[strcspn(kullaniciAdi, "\n")] = '\0';
                
                printf("Sifre: ");
                scanf("%d", &sifre);
                getchar();

                int girisBasarili = 0;
                for(int i = 0; i < kullaniciSayac; i++) {
                    if(strcmp(kullanicilar[i].kullaniciAdi, kullaniciAdi) == 0 && 
                       kullanicilar[i].kullaniciSifre == sifre) {
                        girisBasarili = 1;
                        kullanici_panel(kullaniciAdi);
                        break;
                    }
                }

                if(!girisBasarili) {
                    printf("Hatali kullanici adi veya sifre!\n");
                }
                break;
            }
            case 3:
                printf("Program sonlandiriliyor...\n");
                break;
            default:
                printf("Gecersiz secim!\n");
        }
    } while(secim != 3);
    return 0;
}

void admin_panel() {
    int secim;
    do {
        printf("\n*** ADMIN PANELI ***\n");
        printf("1. Kitap Ekle\n");
        printf("2. Kitap Sil\n");
        printf("3. Kitap Listele\n");
        printf("4. Kullanici Ekle\n");
        printf("5. Kullanici Sil\n");
        printf("6. Kullanici Listele\n");
        printf("7. Ana Menu\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);
        getchar();

        switch(secim) {
            case 1: kitap_ekle(); break;
            case 2: kitap_sil(); break;
            case 3: kitap_listele(); break;
            case 4: kullanici_ekle(); break;
            case 5: kullanici_sil(); break;
            case 6: kullanici_listele(); break;
            case 7: break;
            default: printf("Gecersiz secim!\n");
        }
    } while(secim != 7);
}

void kullanici_panel(char kullaniciAdi[]) {
    int secim;
    
    do {
        printf("\n*** KULLANICI PANELI ***\n");
        printf("1. Kitap Ara\n");
        printf("2. Kitap Odunc Al\n");
        printf("3. Kitap Iade Et\n");
        printf("4. Odunc Kitaplarim\n");
        printf("5. Ana Menu\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);
        getchar();

        switch(secim) {
            case 1: kitap_ara(); break;
            case 2: kitap_odunc_al(kullaniciAdi); break;
            case 3: kitap_iade_et(kullaniciAdi); break;
            case 4: odunc_kitaplari_goster(kullaniciAdi); break;
            case 5: break;
            default: printf("Gecersiz secim!\n");
        }
    } while(secim != 5);
}

void kitap_ekle() {
    if(kitapSayac >= MAX_KITAP) {
        printf("Kitap ekleme limiti doldu!\n");
        return;
    }

    printf("\nKitap Adi: ");
    fgets(kitaplar[kitapSayac].kitapAd, 50, stdin);
    kitaplar[kitapSayac].kitapAd[strcspn(kitaplar[kitapSayac].kitapAd, "\n")] = '\0';
    //new line karakterini temizler

    printf("Yazar Adi: ");
    fgets(kitaplar[kitapSayac].yazarAd, 50, stdin);
    kitaplar[kitapSayac].yazarAd[strcspn(kitaplar[kitapSayac].yazarAd, "\n")] = '\0';

    printf("Kitap ID: ");
    scanf("%d", &kitaplar[kitapSayac].id);
    getchar(); //enter temizliği \n için

    kitaplar[kitapSayac].durum = 1;
    strcpy(kitaplar[kitapSayac].oduncAlanKullanici, "");

    kitapSayac++;
    kitaplari_dosyaya_yaz();
    printf("Kitap basariyla eklendi!\n");
}

void kullanici_ekle() {
    if(kullaniciSayac >= MAX_KULLANICI) {
        printf("Kullanici ekleme limiti doldu!\n");
        return;
    }

    printf("\nKullanici Adi: ");
    fgets(kullanicilar[kullaniciSayac].kullaniciAdi, 50, stdin);
    kullanicilar[kullaniciSayac].kullaniciAdi[strcspn(kullanicilar[kullaniciSayac].kullaniciAdi, "\n")] = '\0';

    printf("Sifre: ");
    scanf("%d", &kullanicilar[kullaniciSayac].kullaniciSifre);
    getchar();

    kullanicilar[kullaniciSayac].oduncKitapId = -1;
    kullaniciSayac++;
    kullanicilari_dosyaya_yaz();
    printf("Kullanici basariyla eklendi!\n");
}

void kitap_sil() {
    int id;
    printf("Silinecek kitap ID: ");
    scanf("%d", &id);
    getchar();

    int index = kitap_id_ara(id);

    if(index == -1) {
        printf("Kitap bulunamadi!\n");
        return;
    }

    for(int i = index; i < kitapSayac-1; i++) {
        kitaplar[i] = kitaplar[i+1];
    }
    kitapSayac--;
    kitaplari_dosyaya_yaz();
    printf("Kitap silindi!\n");
}

void kullanici_sil() {
    kullanici_listele();
    char kullaniciAdi[50];
    printf("\nSilinecek kullanici adi: ");
    fgets(kullaniciAdi, 50, stdin);
    kullaniciAdi[strcspn(kullaniciAdi, "\n")] = '\0';

    int index = -1;
    for(int i = 0; i < kullaniciSayac; i++) {
        if(strcmp(kullanicilar[i].kullaniciAdi, kullaniciAdi) == 0) {
            index = i;
            break;
        }
    }

    if(index == -1) {
        printf("Kullanici bulunamadi!\n");
        return;
    }

    // Kullanıcının ödünç aldığı kitap var mı kontrol et
    if(kullanicilar[index].oduncKitapId != -1) {
        printf("Bu kullanici odunc kitap aldığı için silinemez!\n");
        return;
    }

    for(int i = index; i < kullaniciSayac-1; i++) {
        kullanicilar[i] = kullanicilar[i+1];
    }
    kullaniciSayac--;
    kullanicilari_dosyaya_yaz();
    printf("Kullanici silindi!\n");
}

void kitap_listele() {
    printf("\n*** KITAP LISTESI ***\n");
    printf("ID\tKitap Adi\tYazar Adi\tDurum\tOdunc Alan\n");
    printf("-------------------------------------------------------------------------\n");
    
    for(int i = 0; i < kitapSayac; i++) {
        printf("%d\t%s\t%s\t%s\t%s\n", 
               kitaplar[i].id,
               kitaplar[i].kitapAd,
               kitaplar[i].yazarAd,
               kitaplar[i].durum ? "Mevcut" : "Odunc",
               kitaplar[i].durum ? "-" : kitaplar[i].oduncAlanKullanici);
    }
}

void kullanici_listele() {
    printf("\n*** KULLANICI LISTESI ***\n");
    printf("Kullanici Adi\t\tOdunc Kitap ID\n");
    printf("----------------------------------------\n");
    
    for(int i = 0; i < kullaniciSayac; i++) {
        printf("%-20s\t%d\n", 
               kullanicilar[i].kullaniciAdi,
               kullanicilar[i].oduncKitapId);
    }
}

void kitap_ara() {
    char arama[50];
    printf("Aranacak kitap adi veya yazar adi: ");
    fgets(arama, 50, stdin);
    arama[strcspn(arama, "\n")] = '\0';

    printf("\n*** ARAMA SONUCLARI ***\n");
    int bulundu = 0;
    for(int i = 0; i < kitapSayac; i++) {
        if(strstr(kitaplar[i].kitapAd, arama) || strstr(kitaplar[i].yazarAd, arama)) {
            printf("ID: %d, Kitap: %s, Yazar: %s, Durum: %s\n",
                   kitaplar[i].id,
                   kitaplar[i].kitapAd,
                   kitaplar[i].yazarAd,
                   kitaplar[i].durum ? "Mevcut" : "Odunc");
            bulundu = 1;
        }
    }
    
    if(!bulundu) {
        printf("Aradiginiz kriterlere uygun kitap bulunamadi.\n");
    }
}

void odunc_kitaplari_goster(char kullaniciAdi[]) {
    printf("\n*** ODUNC ALDIGINIZ KITAPLAR ***\n");
    int bulundu = 0;
    
    for(int i = 0; i < kitapSayac; i++) {
        if(strcmp(kitaplar[i].oduncAlanKullanici, kullaniciAdi) == 0) {
            printf("ID: %d, Kitap: %s, Yazar: %s\n",
                   kitaplar[i].id,
                   kitaplar[i].kitapAd,
                   kitaplar[i].yazarAd);
            bulundu = 1;
        }
    }
    
    if(!bulundu) {
        printf("Odunc aldiginiz kitap bulunmamaktadir.\n");
    }
}

void kitap_odunc_al(char kullaniciAdi[]) {
    kitap_listele();
    int id;
    printf("\nOdunc almak istediginiz kitap ID: ");
    scanf("%d", &id);
    getchar();

    int index = kitap_id_ara(id);
    if(index == -1) {
        printf("Kitap bulunamadi!\n");
        return;
    }

    if(kitaplar[index].durum == 0) {
        printf("Bu kitap zaten odunc alinmis!\n");
        return;
    }

    // Kitabı ödünç ver
    kitaplar[index].durum = 0;
    strcpy(kitaplar[index].oduncAlanKullanici, kullaniciAdi);

    // Kullanıcının ödünç kitap ID'sini güncelle
    for(int i = 0; i < kullaniciSayac; i++) {
        if(strcmp(kullanicilar[i].kullaniciAdi, kullaniciAdi) == 0) {
            kullanicilar[i].oduncKitapId = id;
            break;
        }
    }

    kitaplari_dosyaya_yaz();
    kullanicilari_dosyaya_yaz();
    printf("Kitap odunc alindi!\n");
}

void kitap_iade_et(char kullaniciAdi[]) {
    odunc_kitaplari_goster(kullaniciAdi);
    int id;
    printf("\nIade etmek istediginiz kitap ID: ");
    scanf("%d", &id);
    getchar();

    int index = kitap_id_ara(id);
    if(index == -1) {
        printf("Kitap bulunamadi!\n");
        return;
    }

    if(strcmp(kitaplar[index].oduncAlanKullanici, kullaniciAdi) != 0) {
        printf("Bu kitap sizin tarafinizdan odunc alinmamis!\n");
        return;
    }

    // Kitabı iade et
    kitaplar[index].durum = 1;
    strcpy(kitaplar[index].oduncAlanKullanici, "");

    // Kullanıcının ödünç kitap ID'sini sıfırla
    for(int i = 0; i < kullaniciSayac; i++) {
        if(strcmp(kullanicilar[i].kullaniciAdi, kullaniciAdi) == 0) {
            kullanicilar[i].oduncKitapId = -1;
            break;
        }
    }

    kitaplari_dosyaya_yaz();
    kullanicilari_dosyaya_yaz();
    printf("Kitap iade edildi!\n");
}

// Dosya işlemleri
void kitaplari_dosyaya_yaz() {
    FILE *dosya = fopen("kitaplar.txt", "w");
    if(dosya == NULL) {
        printf("Kitaplar dosyasi acilamadi!\n");
        return;
    }

    for(int i = 0; i < kitapSayac; i++) {
        fprintf(dosya, "%d;%s;%s;%d;%s\n",
                kitaplar[i].id,
                kitaplar[i].kitapAd,
                kitaplar[i].yazarAd,
                kitaplar[i].durum,
                kitaplar[i].oduncAlanKullanici);
    }
    fclose(dosya);
}

void kullanicilari_dosyaya_yaz() {
    FILE *dosya = fopen("kullanicilar.txt", "w");
    if(dosya == NULL) {
        printf("Kullanicilar dosyasi acilamadi!\n");
        return;
    }

    for(int i = 0; i < kullaniciSayac; i++) {
        fprintf(dosya, "%s;%d;%d\n",
                kullanicilar[i].kullaniciAdi,
                kullanicilar[i].kullaniciSifre,
                kullanicilar[i].oduncKitapId);
    }
    fclose(dosya);
}

void kitaplari_dosyadan_oku() {
    FILE *dosya = fopen("kitaplar.txt", "r");
    if(dosya == NULL) {
        printf("Kitaplar dosyasi bulunamadi. Yeni dosya olusturulacak.\n");
        return;
    }

    kitapSayac = 0;
    while(fscanf(dosya, "%d;%[^;];%[^;];%d;%[^\n]\n",
                &kitaplar[kitapSayac].id,
                kitaplar[kitapSayac].kitapAd,
                kitaplar[kitapSayac].yazarAd,
                &kitaplar[kitapSayac].durum,
                kitaplar[kitapSayac].oduncAlanKullanici) == 5) {
        kitapSayac++;
        if(kitapSayac >= MAX_KITAP) break;
    }

    fclose(dosya);
}

void kullanicilari_dosyadan_oku() {
    FILE *dosya = fopen("kullanicilar.txt", "r");
    if(dosya == NULL) {
        printf("Kullanicilar dosyasi bulunamadi. Yeni dosya olusturulacak.\n");
        return;
    }

    kullaniciSayac = 0;
    while(fscanf(dosya, "%[^;];%d;%d\n",
                kullanicilar[kullaniciSayac].kullaniciAdi,
                &kullanicilar[kullaniciSayac].kullaniciSifre,
                &kullanicilar[kullaniciSayac].oduncKitapId) == 3) {
        kullaniciSayac++;
        if(kullaniciSayac >= MAX_KULLANICI) break;
    }

    fclose(dosya);
}

// Yardımcı fonksiyonlar
int kitap_id_ara(int id) {
    for(int i = 0; i < kitapSayac; i++) {
        if(kitaplar[i].id == id) {
            return i;
        }
    }
    return -1;
}                                          
