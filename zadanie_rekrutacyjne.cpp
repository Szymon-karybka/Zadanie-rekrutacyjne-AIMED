#include <iostream>
#include<fstream>
#include <iomanip>
#include<vector>
#include<iomanip>
#include<cmath>
#include"zmiana_string_double.cpp"
#include<algorithm>
#include"licz_srednia.cpp"

using namespace std;

class pacjent{
public:
    double id;
    double etykieta;
    vector<double> cechy;
};

class odleglosc{
public:
    double dystans;
    double etykieta;
    double id;
};


double licz_srednia(const vector<pacjent>& train_fold, int indeks_cechy) {
    double licznik=0;
    double suma=0.0;
    int rozmiar=train_fold.size();
    for (int i=0;i<rozmiar;i++) {
        suma=suma+train_fold[i].cechy[indeks_cechy];
        licznik++;
    }

    double wynik;
    wynik=suma/licznik;


    return  wynik;

}
double licz_odchylenie(const vector<pacjent>& train_fold, const vector<double> &wektor_srednich, int indeks_cechy) {

    int rozmiar_train_fold=train_fold.size();
    double licznik_ulamka=0;
    int licznik=0;
    for (int i=0;i<rozmiar_train_fold;i++) {
        licznik_ulamka=licznik_ulamka+pow(train_fold[i].cechy[indeks_cechy]-wektor_srednich[indeks_cechy],2);
        licznik++;

    }
    double odchylenie=sqrt(licznik_ulamka/(licznik));

    return odchylenie;
}

double licz_dystans(pacjent& pacjent_train, pacjent &pacjent_test) {
    int ilosc_cech=12;
    double suma=0.0;
    for (int i=0;i<ilosc_cech;i++) {
        suma=suma+pow((pacjent_test.cechy[i]-pacjent_train.cechy[i]),2);
    }
    double wynik=suma;
    return wynik;
}

void sortuj(int lewy_indeks,int prawy_indeks, vector<odleglosc> &wektor_odleglosci) {
    int j=lewy_indeks;
    int i=lewy_indeks-1;
    int pivot=prawy_indeks;
    if (lewy_indeks>=prawy_indeks) {
        return;
    }

    while (j<pivot) {

        if (wektor_odleglosci[j].dystans>wektor_odleglosci[pivot].dystans) {
            j++;
        }
        else if (wektor_odleglosci[j].dystans<= wektor_odleglosci[pivot].dystans) {

            i++;
            swap(wektor_odleglosci[i],wektor_odleglosci[j]);
            j++;

        }

    }
    i++;

    swap(wektor_odleglosci[i],wektor_odleglosci[pivot]);
    int pomijana_wartosc=i;
    if (lewy_indeks<pomijana_wartosc-1) {
        sortuj(lewy_indeks,pomijana_wartosc-1,wektor_odleglosci);
    }
    if (prawy_indeks>pomijana_wartosc+1) {
        sortuj(pomijana_wartosc+1,prawy_indeks,wektor_odleglosci);
    }

}
int main()
{
    //****************************otworzenie pliku, zgranie nagłowka, wyliczenie ilości cech
    ifstream plik;
    plik.open("C:/Users/konop/Desktop/studia/AIMED/task_data.csv");
    string naglowek;
    getline(plik,naglowek);
    string zmienna;

    int licznik_przecinkow=0;
    int rozmiar_naglowek=naglowek.length();
    for (int j=0;j<rozmiar_naglowek;j++) {
        if (naglowek[j]==',') {
            licznik_przecinkow++;
        }
    }
    int ilosc_cech=licznik_przecinkow-2;
    //***************************otworzenie pliku, zgranie nagłowka, wyliczenie ilości cech


    vector<pacjent>dane;  // Stworzenie wektora obiektów pacjent


    // Sczytywanie linia po linii id,etykiety,oraz cech pacjentów, i zapisanie ich do wektora pacjentów-----------------------------------------
    while (plik && plik.peek()!=EOF) {
        pacjent pacjent;
        if (plik.peek()=='"') {
            plik.ignore();
        }
        getline (plik,zmienna,',');
        pacjent.id=zmiana_string_double(zmienna);
        getline(plik,zmienna,',');
        pacjent.etykieta=zmiana_string_double(zmienna);

        for(int i=0;i<=ilosc_cech;i++) { // DLACZEGO DAŁEM <=? BO LICZNIK CECH JEST TROCHĘ ŹLE ZDEFINIOWANY I WYNOSI 11 A NIE 12, A CECH JEST 12.
            // JEŻELI DAM ZNAK < A WE WZORZE NA ILOSC CECH DAM -1 A NIE -2 TO PROGRAM SIE WYWALA, WIEC NIECH JUZ TAK ZOSTANIE XD
            if (plik.peek()=='"') {
                plik.ignore();
                plik.ignore();
                getline(plik,zmienna,'"');
                pacjent.cechy.push_back(zmiana_string_double(zmienna));
                plik.ignore();
                if ( plik.peek() == ',') {
                    plik.ignore();
                }
            }
            else {
                if (i==ilosc_cech) {
                    getline(plik,zmienna,'"');
                    pacjent.cechy.push_back(zmiana_string_double(zmienna));
                    plik.ignore();
                    break;
                }
                getline(plik,zmienna,',');
                pacjent.cechy.push_back(zmiana_string_double(zmienna));
            }
        }
        dane.push_back(pacjent);
    }
    // Sczytywanie linia po linii id,etykiety,oraz cech pacjentów, i zapisanie ich do wektora pacjentów----------------------------------------


    //tworzye wektory pacjentow zdrowych i chorych aby równomiernie rozdzilić ich do test i train foldu. Tworze tez wektor train i test foldu
    vector<pacjent> pacjenci_chorzy;
    vector<pacjent> pacjenci_zdrowi;
    vector<pacjent> train_fold;
    vector<pacjent> test_fold;
    //tworzye wektory pacjentow zdrowych i chorych aby równomiernie rozdzilić ich do test i train foldu. Tworze tez wektor train i test foldu


    //przyporządkowanie pacjentów zdrowych i chorych do odpowiednich wektorów
    for ( int i=0;i<dane.size();i++) {
        if (dane[i].etykieta==1) {
            pacjenci_zdrowi.push_back(dane[i]);
        }
        else if (dane[i].etykieta==0){
            pacjenci_chorzy.push_back(dane[i]);
        }
    }
    //przyporządkowanie pacjentów zdrowych i chorych do odpowiednich wektorów


    //podzielenie pacjentow na train i test fold. Każdy fold ma 2 chorych pacjentów, poza jednym. ROZMIAR FOLDA TESTOWEGO:9!!!!
    int ilosc_pacjentow_chorych=pacjenci_chorzy.size();
    int ilosc_pacjentow_zdrowych=pacjenci_zdrowi.size();


    int ilosc_chorych_w_test_fold=2;      //wartosci ustalone przezemnie
    int ilosc_zdrowych_w_test_fold=7;

    for (int i=0;i<ilosc_pacjentow_chorych;i++) {    //wkładam do wektorów train i test pacjentów chorych
        if (i<ilosc_chorych_w_test_fold) {
            test_fold.push_back(pacjenci_chorzy[i]);
        }
        else {
            train_fold.push_back(pacjenci_chorzy[i]);
        }
    }

    for (int j=0;j<ilosc_pacjentow_zdrowych;j++) {     //wkładam do wektorów pacjentów zdrowych
        if (j<ilosc_zdrowych_w_test_fold) {
            test_fold.push_back(pacjenci_zdrowi[j]);
        }
        else {
            train_fold.push_back(pacjenci_zdrowi[j]);
        }
    }
    //podzielenie pacjentow na train i test fold. Każdy fold ma 2 chorych pacjentów, poza jednym. ROZMIAR FOLDA TESTOWEGO:9!!!!


    //liczenie średniej i odchylenia dla każdej cechy w train foldzie
    vector<double>wektor_srednich;
    vector<double>wektor_odchylen;
    wektor_odchylen.reserve(ilosc_cech);
    wektor_srednich.reserve(ilosc_cech);
    for (int i=0;i<=ilosc_cech;i++) {
        double srednia=licz_srednia(train_fold,i);
        wektor_srednich.push_back(srednia);
    }
    for (int i=0;i<=ilosc_cech;i++) {
        double odchylenie=licz_odchylenie(train_fold,wektor_srednich,i);
        if (odchylenie==0.0) {
            odchylenie=1.0;       //zabezpieczenie przez dzieleniem przez 0 w następnym etapie standaryzacji
        }
        wektor_odchylen.push_back(odchylenie);
    }
    //liczenie średniej i odchylenia dla każdej cechy w train foldzie



    //tworze kopie wektorów train i test, które będą miały dane ustandaryzowane danych ze ustandaryzowanymi danymi.
    vector<pacjent>train_fold_standaryzowany=train_fold;
    vector<pacjent>test_fold_standaryzowany=test_fold;
    for (int i=0;i<train_fold.size();i++) {
        for (int j=0;j<=ilosc_cech;j++) {
            double wartosc;
            wartosc=(train_fold[i].cechy[j]-wektor_srednich[j])/wektor_odchylen[j];
            train_fold_standaryzowany[i].cechy[j]=wartosc;
        }
    }
    for (int i=0;i<test_fold.size();i++) {
        for (int j=0;j<=ilosc_cech;j++) {
            double wartosc;
            wartosc=(test_fold[i].cechy[j]-wektor_srednich[j])/wektor_odchylen[j];
            test_fold_standaryzowany[i].cechy[j]=wartosc;
        }
    }
    //tworze kopie wektorów train i test, które będą miały dane ustandaryzowane danych ze ustandaryzowanymi danymi.




    //***************************LICZENIE ODLEGLOSCI MIEDZY PACJENTAMI**************************************************************


int K=5;

    vector<int> wektor_decyzji;
    for (int j=0;j<test_fold_standaryzowany.size();j++) {
        vector<odleglosc> wektor_odleglosc;

        wektor_odleglosc.clear();
        wektor_odleglosc.reserve(train_fold_standaryzowany.size());
        for (int k=0;k<train_fold_standaryzowany.size();k++) {
            double odleglosc_euklidesowa=licz_dystans(train_fold_standaryzowany[k],test_fold_standaryzowany[j]);
            odleglosc dystans_id_etykieta;
            dystans_id_etykieta.dystans=odleglosc_euklidesowa;
            dystans_id_etykieta.etykieta=train_fold_standaryzowany[k].etykieta;
            dystans_id_etykieta.id=train_fold_standaryzowany[k].id;          // PRZECHOWUJE ETYKIETE Z TRAIN FOLDU
            wektor_odleglosc.push_back(dystans_id_etykieta);
        }
        // WYBIERAM K=5
        if (!wektor_odleglosc.empty()) {
            sortuj(0,wektor_odleglosc.size()-1,wektor_odleglosc);
        }

        int licznik_etykiety_0=0;
        int licznik_etykiety_1=0;

        for (int i=0;i<K;i++) {
            if (wektor_odleglosc[i].etykieta==0.0) {
                licznik_etykiety_0++;
            }
            else if (wektor_odleglosc[i].etykieta==1.0) {
                licznik_etykiety_1++;
            }

        }

        if (licznik_etykiety_0>licznik_etykiety_1) {
            wektor_decyzji.push_back(0);
        }
        else if (licznik_etykiety_0<licznik_etykiety_1) {
            wektor_decyzji.push_back(1);
        }

        cout<<"PACJENT :"<<j<<endl;
        for (int i=0;i<K;i++) {
            cout<<"etykieta "<<wektor_odleglosc[i].etykieta<<" dystans: "<<wektor_odleglosc[i].dystans<<endl;
        }
        cout<<endl;
    }
    //ręczne sprawdzenie predykcji:

cout<<"wartosci przewidzaine            "<<"wartosci rzeczywiste"<<endl;
    for (int i=0;i<wektor_decyzji.size();i++) {

        cout<<wektor_decyzji[i]<<"                                        "<<test_fold[i].etykieta<<endl;
    }
}

///////////////////////////////TUTAJ WKLEJAM FUNKCJĘ SORTOWANIA, U MNIE JEST ONA W PLIKU .h 

#include <iostream>
#include<vector>
#include"zmiana_string_double.h"

double zmiana_string_double ( string & zmienna ) //przekazujemy string za pomocą referencji- nie tworzy się kopia, dostaje tylko info jak wygląda przekazywany string
{
    string liczba=zmienna;
    int rozmiar=liczba.length();
    for(int i=0;i<rozmiar;i++) {
        if (liczba[i]==',') {
            liczba[i]='.';
        }
    }
    double zmieniony_string=stod(liczba);
    return zmieniony_string;

}





