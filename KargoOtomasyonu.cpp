#include <iomanip> 
#include <cstring> 
#include <stdlib.h>
#include <conio.h>
#include <stdio.h> 
#include <fstream>                  
#include <iostream>

using namespace std;

struct Kargo
{
	char kargoadi[80];
	char alici[80];
	char gonderen[80];
	double agirlik;
	char kargodurumu[30];
		
};
void KargoKayit();
void KargoListeleme();
void KargoArama();
void KargoSilme();
void KargoDuzenleme();

Kargo kargo;

int main(){
	
	char mainmenu;
	do{
	system("cls");
	
		cout << "|-----------------------------|" << endl ;
		cout << "|      Kargo Otomasyonu       |" << endl ;
        cout << "|      Secim Yapiniz          |" << endl ;
        cout << "|   1- Kargo Kayit            |" << endl ;
        cout << "|   2- Kargo Listeleme        |" << endl ;
        cout << "|   3- Kargo Arama            |" << endl;
        cout << "|   4- Kargo Silme            |" << endl;
        cout << "|   5- Kargo Duzenleme        |" << endl;
        cout << "|-----------------------------|" << endl ;

    char secim;
	cin>> secim;
	
	switch(secim) 
	{
		case '1' : 
		{
		
		KargoKayit();
		break;	
		}
		case '2' : 
		{
		 KargoListeleme()	;
		 break;
		}
		case '3' : 
		{
		 KargoArama()	;
		 break;
		}
		case '4' : 
		{
		 KargoSilme()	;
		 break;
		}
		case '5' : 
		{
		 KargoDuzenleme();
		 break;
		}
	}
	
	cout << "Ana menuye donmek icin (e/E)" <<endl ; 
	mainmenu=getche();
	
    }while(mainmenu=='e'|| mainmenu=='E');
     

return 0;
}

void KargoKayit()
{
	ofstream yaz("kargo.dat",ios::binary |ios::app);
	char secim;
	int adet=0;
	
	do{
	cout << "Kargo Adi Giriniz: ";
	cin>> kargo.kargoadi;
	cout << "Gonderenin Adi: ";
	cin>> kargo.gonderen;
	cout << "Alicinin Adi: ";
	cin>> kargo.alici;
	cout << "Kargo Agirlik (kg): ";
	cin>> kargo.agirlik;
	strcpy(kargo.kargodurumu, "Hazirlaniyor");
	cout<<endl;
	
	yaz.write((char*)&kargo, sizeof(kargo));	
	adet++;	
	cout << "Baska Kargo Eklemek Ister misiniz? (E/H)" << endl;
	secim=getche();
	cout << endl;
	}while(secim=='e' || secim=='E');
	
	cout << adet << " adet kargo eklendi." << endl;
	
	yaz.close();
	
	
}

void KargoListeleme()
{
	
	ifstream oku("kargo.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);
	int kayits=oku.tellg()/sizeof(kargo);
	cout << "Kayitli Toplam Kargo Sayisi:"<< kayits << endl;
	
	if(kayits>0)
	{
		for(int i=0; i<kayits;i++)
		{
			oku.seekg(i*sizeof(kargo));
			oku.read((char*)&kargo, sizeof(kargo));	
		
			cout << i+1 << ". Kargonun Bilgileri"<< endl;
			cout << "Kargo Adi: "<< kargo.kargoadi <<endl ;
			cout << "Gonderen: "<< kargo.gonderen <<endl ;
			cout << "Alici: "<< kargo.alici <<endl ;
			cout << "Agirlik: "<< kargo.agirlik <<" kg "<<endl ;
			cout << "Durum: "<< kargo.kargodurumu <<endl ;
		}
		
		
	}
	else
	cout << "Kayit Bulunamadi..." << endl;

	oku.close();
}
void KargoArama()
{
	
	ifstream oku("kargo.dat",ios::binary);
	
	oku.seekg(0,ios::end);
	int kayits=oku.tellg()/sizeof(kargo);


cout <<"Aranan Kargo Adini Giriniz"<< endl;
char aranan[80];
cin>> aranan;
 		
	if(kayits>0)
	{
		for(int i=0; i<kayits;i++)
		{
			
			oku.seekg(i*sizeof(kargo));
			oku.read((char*)&kargo, sizeof(kargo));
			
			if(strcmp(kargo.kargoadi,aranan)==0)
			{
			cout << "Bulunan Kargonun Bilgileri"<< endl;
			cout << "Kargo Adi: "<< kargo.kargoadi <<endl ;
			cout << "Gonderen Adi: "<< kargo.gonderen <<endl ;
			cout << "Alici Adi: "<< kargo.alici <<endl ;
			cout << "Kargo Agirlik: "<< kargo.agirlik <<" kg "<<endl ;
			cout << "Kargo Durumu: "<< kargo.kargodurumu <<endl ;
		    }
		}
		
		
	}
	else
	cout << "Kayit Bulunamadi..." << endl;

	oku.close();
}

void KargoSilme()
{
	 char aranan[80];
     char secim= ' ';
     bool var=false;
     
    ifstream oku("kargo.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);

	int kayitsayisi=oku.tellg()/sizeof(kargo);
	
     cout<<"Kaydini Silmek Istediginiz Kargo Adini Giriniz: ";
     cin>>aranan;

     for(int i=0;i<kayitsayisi;i++)
     {
            oku.seekg(i*sizeof(kargo));
			oku.read((char*)&kargo, sizeof(kargo));
			
     if(strcmp(kargo.kargoadi,aranan)==0)
       {
                cout<<endl;
                cout<<"Kargonun";
                cout<<"\nAdi : "<<kargo.kargoadi;
                cout<<"\nGondereninin Adi: "<<kargo.gonderen;
                cout<<"\nAlicisinin Adi: "<<kargo.alici;
                cout << "\nAgirligi: "<< kargo.agirlik <<" kg ";
         	 	cout << "Durumu: "<< kargo.alici;			  
                cout<<"\n\nSilmek Istediginiz Kayit Bu Mu? [E/H] : ";
                 secim=getche();
            if(secim == 'H' || secim == 'h')
              {      
			    Kargo yedekkargo;
                ofstream y_dosya("Yedek.dat",ios::app|ios::binary);
                
                strcpy(yedekkargo.kargoadi,kargo.kargoadi);
                strcpy(yedekkargo.gonderen,kargo.gonderen);
                strcpy(yedekkargo.alici,kargo.alici);
                yedekkargo.agirlik = kargo.agirlik;
                strcpy(yedekkargo.kargodurumu,kargo.kargodurumu);
                        
                y_dosya.write((char*)&kargo, sizeof(kargo));
                y_dosya.close();
              }
            if(secim=='e'||secim=='E')
              {
   			   	var=true;
  		 	  }
        }
             else
             {
              Kargo yedekkargo;
              ofstream y_dosya("Yedek.dat",ios::app|ios::binary);
              
              	strcpy(yedekkargo.kargoadi,kargo.kargoadi);
                strcpy(yedekkargo.gonderen,kargo.gonderen);
                strcpy(yedekkargo.alici,kargo.alici);
                yedekkargo.agirlik = kargo.agirlik;
                strcpy(yedekkargo.kargodurumu,kargo.kargodurumu);
                       
              y_dosya.write((char*)&kargo, sizeof(kargo));
              y_dosya.close();
             }
     }
    oku.close();
    if(var)
    {
               remove("kargo.dat");
               rename("Yedek.dat","kargo.dat");
               cout<<"\n Kayit Silindi"<<endl;
    }
    else
    {
               remove("Yedek.dat");
               cout<<"\n Kayit Bulunamadi"<<endl;                  
    }
	
	
}

void KargoDuzenleme()
{
	 char aranan[80];
     char secim= ' ';
     bool var=false;
     
    ifstream oku("kargo.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);

	int kayitsayisi=oku.tellg()/sizeof(kargo);
		
     cout<<"Kaydini Duzelteceginiz Kargo Adini Giriniz: ";
     cin>>aranan;

     for(int i=0;i<kayitsayisi;i++)
     {
            oku.seekg(i*sizeof(kargo));
			oku.read((char*)&kargo, sizeof(kargo));
			
     		if(strcmp(kargo.kargoadi,aranan)==0)
     		  {
     		  	
                cout<<endl;
                cout<<"Kargonun";
                cout<<"\nAdi : "<<kargo.kargoadi;
                cout<<"\nGondereninin Adi: "<<kargo.gonderen;
                cout<<"\nAlicisinin Adi: "<<kargo.alici;
                cout << "\nAgirligi: "<< kargo.agirlik <<" kg ";
         	 	cout << "Durumu: "<< kargo.alici;			  
                 
                  cout<<"\n\nDuzeltmek Istediginiz Kayit Bu Mu? [E/H] : ";
                  secim=getche();
                  if(secim == 'E' || secim == 'e')
                  {
                     	var=true;
                        ofstream dosya("Yedek.dat",ios::app|ios::binary);
                        cout << "\nKargo Adi Giriniz: ";
						cin>> kargo.kargoadi;
						cout << "Gonderenin Adini Giriniz: ";
						cin>> kargo.gonderen;
						cout << "Alicinin Adini Giriniz: ";
						cin>> kargo.alici;
						cout << "Kargonun Agirligini Giriniz: ";
						cin>> kargo.agirlik;
						cout << "Kargonun Durumunu Giriniz: ";
						cin>> kargo.kargodurumu;
						cout << endl;
		  
                        dosya.write((char*)&kargo, sizeof(kargo));
                        dosya.close();
            	  }
            	 else
                 	{
                         Kargo yedekkargo;
                         ofstream y_dosya;
                         y_dosya.open("Yedek.dat",ios::app|ios::binary);
                         
                    	strcpy(yedekkargo.kargoadi,kargo.kargoadi);
                		strcpy(yedekkargo.gonderen,kargo.gonderen);
                		strcpy(yedekkargo.alici,kargo.alici);
                		yedekkargo.agirlik = kargo.agirlik;
               			strcpy(yedekkargo.kargodurumu,kargo.kargodurumu);
                         
             			 y_dosya.write((char*)&yedekkargo, sizeof(yedekkargo));
                         y_dosya.close();
                   }
     }
 }
    oku.close();
    if(var)
    {
               remove("kargo.dat");
               rename("Yedek.dat","kargo.dat");
               cout<<"\nKayit Duzenlendi."<<endl;
    }
    else
    {
               remove("Yedek.dat");
               cout<<"\nKayit Bulunamadi"<<endl;                  
    }

}


