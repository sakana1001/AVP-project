#include <stdio.h>
#include <stdlib.h>
#define C_SU 4186.0 // suyun ozgul isisi (J/kg.K)
void enBK(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void deney1(const char **malz, const double *c, char *isim, int sicil);
void deney2(const char **malz, const double *c, char *isim, int sicil);
void deney3(const char **malz, const double *ro, char *isim, int sicil);
void deney4(const char **malz, const double *ro, const double *c, char *isim, int sicil);
void deney5(const char **malz, const double *alfa, char *isim, int sicil);
void deney6(const char **malz, const double *alfa, char *isim, int sicil);
void deney7(const char **malz, const double *k, char *isim, int sicil);
void deney8(const char **malz, const double *c, char *isim, int sicil);
void deney9(const char **malz, const double *c, char *isim, int sicil);

int main(){

    const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus","Altin", "Kursun", "Titanyum", "Cam"};// * harf harf değil kelime olarak tutulamsını saglıo
    double ozgulIsi[8] = {900, 385, 450, 235, 129, 128, 523, 840};
    double ozkutle[8] = {2700, 8960, 7870, 10490, 19300, 11340,4510,2500};
    double buk[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6}; //e yazıyoruz çünkü c de üs ^ değil xor demek
    double iletkenlik[8] = {237,401,80,429,318,35,22,1.0};



    int  sicilno, deneySayisi=0 ;
    char isim[60];
    printf("Isim giriniz:");
    gets(isim);
    printf("Sicil numarasi giriniz:");
    scanf("%d", &sicilno);

    int secim;
    do{
        printf("\nYapmak istediginiz deneyi seciniz.\n");
        printf("\n1. Isi Miktari Deneyi\n2. Sicaklik Degisimi Deneyi\n3. Kutle Olcum Deneyi\n4. Isi Sigasi Deneyi\n5. Boyca Uzama Deneyi\n6. Hacimce Genlesme Deneyi\n7. Isi Iletimi Deneyi\n8. Isitici Suresi Deneyi\n9. Isil Denge (Kalorimetre) Deneyi\n0-Cikis\n");
        printf("Seciminiz:");
        scanf("%d",&secim);
        if (secim>9 || secim<0)
            printf("!Lutfen gecerli bir sayi giriniz!\n");
        switch (secim){
            case 1:
                 deney1(malzemeler, ozgulIsi, isim,sicilno);
                 deneySayisi++; break;
            case 2:
                deney2(malzemeler, ozgulIsi, isim, sicilno);
                deneySayisi++; break;
            case 3:
                deney3(malzemeler, ozkutle, isim, sicilno);
                deneySayisi++; break;
            case 4:
                deney4(malzemeler, ozkutle, ozgulIsi, isim, sicilno);
                deneySayisi++; break;
            case 5:
                deney5(malzemeler, buk, isim, sicilno);
                deneySayisi++; break;
            case 6:
                deney6(malzemeler, buk, isim, sicilno);
                deneySayisi++; break;
            case 7:
                deney7(malzemeler, iletkenlik, isim, sicilno);
                deneySayisi++; break;
            case 8:
                deney8(malzemeler, ozgulIsi, isim, sicilno);
                deneySayisi++; break;
            case 9:
                deney9(malzemeler, ozgulIsi, isim, sicilno);
                deneySayisi++; break;}
    }while (secim !=0);


    printf("\n******=DENEY OZETI=******\n");
    printf("Muhendis Adi:%s\n",isim);
    printf("Sicil Numarasi:%d\n",sicilno);
    if (deneySayisi==0)
        printf("Hic deney yapilmadi.\n");
    else
        printf("%d adet deney yapildi.\n",deneySayisi);

    return 0;

}
void enBK(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;

    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis))
            *maxIndis = i;
        if (*(sonuclar + i) < *(sonuclar + *minIndis))
            *minIndis = i;
    }
}

void deney1(const char **malz, const double *c, char *isim, int sicil){ // deney 1---------------

    double m, dT;
    printf("Kutle giriniz(kg): ");
    scanf("%lf",&m);
    m = (m > 0) ? m : -m; // ternary ile mutlak değer
    printf("Sicaklik degisimini giriniz: ");
    scanf("%lf",&dT); //dt negatif olabilir
    double *sonuc = (double *) malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;}

    for (int i = 0; i < 8; i++)
        *(sonuc + i) = m * *(c + i) * dT;       // Q = m * c * dT

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %d\n", sicil);
    printf("Deney 1  : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", m, dT);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : Q = %.2f J\n", *(malz + i), *(sonuc + i));
    printf("------------------------------------\n");

    int maxI, minI;
    enBK(sonuc, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f J)\n", *(malz + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f J)\n", *(malz + minI), *(sonuc + minI));

    if (dT < 0)
        printf("Yorum: dT negatif, cisim isi verdi.\n");
    else if (dT > 0)
        printf("Yorum: dT pozitif, cisim isi aldi.\n");
    else
        printf("Yorum: dT sifir, isi alisverisi olmadi.\n");

    free(sonuc);}
void deney3(const char **malz, const double *ro, char *isim, int sicil){ // deney 3 ----------------------

    double v;
    printf("Numunenin hacmini giriniz(m^3): ");
    scanf("%lf",&v);
    v = (v > 0) ? v : -v; // ternary ile mutlak değer


    double *sonuc = (double *) malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;}


    for (int i = 0; i < 8; i++)
         *(sonuc + i) = *(ro + i) * v;           // m = ro * V

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %d\n", sicil);
    printf("Deney 3  : Kutle Olcumu (V = %.4f m^3)\n", v);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : m = %.2f kg\n", *(malz + i), *(sonuc + i));
    printf("------------------------------------\n");

    int maxI, minI;
    enBK(sonuc, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f kg)\n", *(malz + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f kg)\n", *(malz + minI), *(sonuc + minI));
    printf("Yorum: Ayni hacimde ozkutlesi buyuk olan malzeme daha agirdir.\n");

    free(sonuc);
}

void deney2(const char **malz, const double *c, char *isim, int sicil){ // deney 2 ----------------------

    double Q, m;
    printf("Cisme verilen isiyi giriniz (J): ");
    scanf("%lf", &Q);                       // Q negatif olabilir
    do {
        printf("Kutle giriniz (kg): ");
        scanf("%lf", &m);
        m = (m > 0) ? m : -m;               // ternary ile mutlak deger
        if (m == 0)
            printf("!Kutle sifir olamaz (sifira bolme). Tekrar giriniz!\n");
    } while (m == 0);

    double *sonuc = (double *) malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;}

    for (int i = 0; i < 8; i++)
        *(sonuc + i) = Q / (m * *(c + i));  // dT = Q / (m * c)

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %d\n", sicil);
    printf("Deney 2  : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", Q, m);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : dT = %.2f C\n", *(malz + i), *(sonuc + i));
    printf("------------------------------------\n");

    int maxI, minI;
    enBK(sonuc, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f C)\n", *(malz + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f C)\n", *(malz + minI), *(sonuc + minI));
    printf("Yorum: Ozgul isisi kucuk olan malzemenin sicakligi ayni isiyla daha cok degisir.\n");

    free(sonuc);
}

void deney4(const char **malz, const double *ro, const double *c, char *isim, int sicil){ // deney 4 -----

    double v;
    printf("Numunenin hacmini giriniz (m^3): ");
    scanf("%lf", &v);
    v = (v > 0) ? v : -v;                   // ternary ile mutlak deger

    double *sonuc = (double *) malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;}

    for (int i = 0; i < 8; i++)
        *(sonuc + i) = *(ro + i) * v * *(c + i);   // C = ro * V * c (once kutle ro*V bulunur)

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %d\n", sicil);
    printf("Deney 4  : Isi Sigasi (V = %.4f m^3)\n", v);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : m = %8.2f kg   C = %.2f J/K\n", *(malz + i), *(ro + i) * v, *(sonuc + i));
    printf("------------------------------------\n");

    int maxI, minI;
    enBK(sonuc, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f J/K)\n", *(malz + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f J/K)\n", *(malz + minI), *(sonuc + minI));
    printf("Yorum: Isi sigasi buyuk olan malzemeyi 1 K isitmak icin daha cok isi gerekir.\n");

    free(sonuc);
}

void deney5(const char **malz, const double *alfa, char *isim, int sicil){ // deney 5 ------------------

    double L0, dT;
    printf("Cubugun ilk boyunu giriniz (m): ");
    scanf("%lf", &L0);
    L0 = (L0 > 0) ? L0 : -L0;               // ternary ile mutlak deger
    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", &dT);                      // dT negatif olabilir

    double *sonuc = (double *) malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;}

    for (int i = 0; i < 8; i++)
        *(sonuc + i) = L0 * *(alfa + i) * dT * 1000.0;  // dL = L0 * alfa * dT, m -> mm

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %d\n", sicil);
    printf("Deney 5  : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", L0, dT);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)                // L = L0 + dL (dL mm -> m icin /1000)
        printf("%-10s : dL = %.2f mm   L = %.6f m\n", *(malz + i), *(sonuc + i), L0 + *(sonuc + i) / 1000.0);
    printf("------------------------------------\n");

    int maxI, minI;
    enBK(sonuc, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f mm)\n", *(malz + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f mm)\n", *(malz + minI), *(sonuc + minI));
    if (dT < 0)
        printf("Yorum: dT negatif, cubuklar kisaldi.\n");
    else if (dT > 0)
        printf("Yorum: dT pozitif, cubuklar uzadi. Alfa katsayisi buyuk olan daha cok uzar.\n");
    else
        printf("Yorum: dT sifir, boy degismedi.\n");

    free(sonuc);
}

void deney6(const char **malz, const double *alfa, char *isim, int sicil){ // deney 6 ------------------

    double V0, dT;
    printf("Cismin ilk hacmini giriniz (m^3): ");
    scanf("%lf", &V0);
    V0 = (V0 > 0) ? V0 : -V0;               // ternary ile mutlak deger
    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", &dT);                      // dT negatif olabilir

    double *sonuc = (double *) malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;}

    for (int i = 0; i < 8; i++)
        *(sonuc + i) = V0 * (3 * *(alfa + i)) * dT * 1e6;  // dV = V0 * 3alfa * dT, m^3 -> cm^3

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %d\n", sicil);
    printf("Deney 6  : Hacimce Genlesme (V0 = %.4f m^3, dT = %.2f C)\n", V0, dT);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : dV = %.2f cm^3\n", *(malz + i), *(sonuc + i));
    printf("------------------------------------\n");

    int maxI, minI;
    enBK(sonuc, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f cm^3)\n", *(malz + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f cm^3)\n", *(malz + minI), *(sonuc + minI));
    printf("Yorum: Hacimce genlesme katsayisi yaklasik 3 alfa alindi.\n");

    free(sonuc);
}

void deney7(const char **malz, const double *k, char *isim, int sicil){ // deney 7 ---------------------

    double A, d, T1, T2;
    printf("Levhanin alanini giriniz (m^2): ");
    scanf("%lf", &A);
    A = (A > 0) ? A : -A;                   // ternary ile mutlak deger
    do {
        printf("Levhanin kalinligini giriniz (m): ");
        scanf("%lf", &d);
        d = (d > 0) ? d : -d;               // ternary ile mutlak deger
        if (d == 0)
            printf("!Kalinlik sifir olamaz (sifira bolme). Tekrar giriniz!\n");
    } while (d == 0);
    printf("Sicak tarafin sicakligini giriniz (C): ");
    scanf("%lf", &T1);
    printf("Soguk tarafin sicakligini giriniz (C): ");
    scanf("%lf", &T2);

    double *sonuc = (double *) malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;}

    for (int i = 0; i < 8; i++)
        *(sonuc + i) = *(k + i) * A * (T1 - T2) / d;  // P = k * A * (T1 - T2) / d

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %d\n", sicil);
    printf("Deney 7  : Isi Iletimi (A = %.2f m^2, d = %.4f m, T1 = %.2f C, T2 = %.2f C)\n", A, d, T1, T2);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : P = %.2f W\n", *(malz + i), *(sonuc + i));
    printf("------------------------------------\n");

    int maxI, minI;
    enBK(sonuc, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f W)\n", *(malz + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f W)\n", *(malz + minI), *(sonuc + minI));
    if (T1 > T2)
        printf("Yorum: Isi 1. taraftan 2. tarafa akiyor. Iletkenligi buyuk olan daha cok isi iletir.\n");
    else if (T1 < T2)
        printf("Yorum: P negatif, isi 2. taraftan 1. tarafa akiyor.\n");
    else
        printf("Yorum: Sicakliklar esit, isi akisi yok.\n");

    free(sonuc);
}

void deney8(const char **malz, const double *c, char *isim, int sicil){ // deney 8 ---------------------

    double m, dT, P;
    printf("Kutle giriniz (kg): ");
    scanf("%lf", &m);
    m = (m > 0) ? m : -m;                   // ternary ile mutlak deger
    do {
        printf("Istenen sicaklik artisini giriniz (C): ");
        scanf("%lf", &dT);
        if (dT < 0)
            printf("!Isitici sogutma yapamaz, dT negatif olamaz. Tekrar giriniz!\n");
    } while (dT < 0);
    do {
        printf("Isiticinin gucunu giriniz (W): ");
        scanf("%lf", &P);
        P = (P > 0) ? P : -P;               // ternary ile mutlak deger
        if (P == 0)
            printf("!Guc sifir olamaz (sifira bolme). Tekrar giriniz!\n");
    } while (P == 0);

    double *sonuc = (double *) malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;}

    for (int i = 0; i < 8; i++)
        *(sonuc + i) = m * *(c + i) * dT / P;   // t = m * c * dT / P

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %d\n", sicil);
    printf("Deney 8  : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", m, dT, P);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        int toplam = (int) *(sonuc + i);        // saniyeyi tam sayiya cevir
        printf("%-10s : t = %.2f s  (%d dk : %d sn)\n", *(malz + i), *(sonuc + i), toplam / 60, toplam % 60);
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBK(sonuc, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f s)\n", *(malz + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f s)\n", *(malz + minI), *(sonuc + minI));
    printf("Yorum: Ozgul isisi buyuk olan malzemeyi isitmak daha uzun surer.\n");

    free(sonuc);
}

void deney9(const char **malz, const double *c, char *isim, int sicil){ // deney 9 ---------------------

    double m1, T1, m2, T2;
    do {
        printf("Malzemenin kutlesini giriniz m1 (kg): ");
        scanf("%lf", &m1);
        m1 = (m1 > 0) ? m1 : -m1;           // ternary ile mutlak deger
        printf("Malzemenin sicakligini giriniz T1 (C): ");
        scanf("%lf", &T1);
        printf("Suyun kutlesini giriniz m2 (kg): ");
        scanf("%lf", &m2);
        m2 = (m2 > 0) ? m2 : -m2;           // ternary ile mutlak deger
        printf("Suyun sicakligini giriniz T2 (C): ");
        scanf("%lf", &T2);
        if (m1 == 0 && m2 == 0)
            printf("!m1 ve m2 birlikte sifir olamaz (sifira bolme). Tekrar giriniz!\n");
    } while (m1 == 0 && m2 == 0);

    double *sonuc = (double *) malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;}

    for (int i = 0; i < 8; i++)   // Tson = (m1*c*T1 + m2*csu*T2) / (m1*c + m2*csu)
        *(sonuc + i) = (m1 * *(c + i) * T1 + m2 * C_SU * T2) / (m1 * *(c + i) + m2 * C_SU);

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %d\n", sicil);
    printf("Deney 9  : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n", m1, T1, m2, T2);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : Tson = %.2f C\n", *(malz + i), *(sonuc + i));
    printf("------------------------------------\n");

    int maxI, minI;
    enBK(sonuc, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f C)\n", *(malz + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f C)\n", *(malz + minI), *(sonuc + minI));
    if (T1 > T2)
        printf("Yorum: Malzeme isi verdi, su isi aldi.\n");
    else if (T1 < T2)
        printf("Yorum: Su isi verdi, malzeme isi aldi.\n");
    else
        printf("Yorum: Sicakliklar esit, isi alisverisi olmadi.\n");

    free(sonuc);
}
