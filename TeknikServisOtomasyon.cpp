#include <iomanip> 
#include <cstring> 
#include <stdlib.h>
#include <conio.h>
#include <stdio.h> 
#include <fstream>                  
#include <iostream>

using namespace std;


struct Servis
{
	char musteri_ad[80];
	char cihaz_model[80]; 
	char takip_no[5];     
	char durum;	         
};

void KayitEkle();
void KayitListeleme();
void KayitArama();
void KayitSil();
void KayitDuzenle();


Servis cihaz;

int main(){
	
	char anamenu;
	do{
	system("cls");
	
	cout << "|---Teknik Servis Otomasyonu---|" << endl ;
	cout << "|       Islem Seciniz          |" << endl ;
	cout << "|   1- Cihaz Kayit Ekle        |" << endl ;
	cout << "|   2- Kayitlari Listele       |" << endl ;
	cout << "|   3- Cihaz Arama             |"<< endl;
	cout << "|   4- Kayit Sil               |"<< endl;
	cout << "|   5- Kayit Duzenle           |"<< endl;
	cout << "|------------------------------|" << endl ;
    char secim;
	cin>> secim;
	
	switch(secim) 
	{
		case '1' : 
		{
		KayitEkle();
		break;	
		}
		case '2' : 
		{
		 KayitListeleme()	;
		 break;
		}
		case '3' : 
		{
		 KayitArama()	;
		 break;
		}
		case '4' : 
		{
		 KayitSil()	;
		 break;
		}
		case '5' : 
		{
		 KayitDuzenle();
		 break;
		}
	}
	
	cout << "Anamenuye Donmek icin: a basin cikmak icin: c" <<endl ; 
	anamenu=getche();
	
    }while(anamenu=='a');
     

return 0;
}

void KayitEkle()
{

	ofstream yaz("servis.dat",ios::binary |ios::app);
	char secim;
	int adet=0;
	
	do{
	cout << "Musteri Adi Giriniz" << endl;
	cin>> cihaz.musteri_ad;
	cout << "Cihaz Modeli Giriniz" << endl;
	cin>> cihaz.cihaz_model;
	cout << "Takip No Giriniz" << endl;
	cin>> cihaz.takip_no;
	cout << "Durum Giriniz (T:Tamirde / B:Bitti)" << endl;
	cihaz.durum=getche();
	cout << endl;
	yaz.write((char*)&cihaz, sizeof(cihaz));	
	adet++;	
	cout << "Baska Cihaz Eklemek Istermisin (E/H)" << endl;
	secim=getche();
	cout << endl;
	}while(secim=='e' || secim=='E');
	
	cout << adet << " adet Cihaz Eklendi.." << endl;
	
	yaz.close();
}

void KayitListeleme()
{
	
	ifstream oku("servis.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);
	int kayits=oku.tellg()/sizeof(cihaz);
	cout << "Toplam Servis Kayit Sayisi:"<< kayits << endl;
	
	if(kayits>0)
	{
		for(int i=0; i<kayits;i++)
		{
			oku.seekg(i*sizeof(cihaz));
			oku.read((char*)&cihaz, sizeof(cihaz));	
		
			cout << i+1 << ". Kayit Bilgileri"<< endl;
			cout << "Musteri Adi: "<< cihaz.musteri_ad <<endl ;
			cout << "Cihaz Modeli: "<< cihaz.cihaz_model <<endl ;
			cout << "Takip No: "<< cihaz.takip_no <<endl ;
			
			if(cihaz.durum=='t' || cihaz.durum=='T')
			cout << "Durum: TAMIRDE " <<endl ;
			else if(cihaz.durum=='b' || cihaz.durum=='B')
			cout << "Durum: BITTI " <<endl ;
			else
			cout << "Durum: BELIRSIZ " <<endl;
			
			cout << "-------------------" << endl;
		}
		
		
	}
	else
	cout << "Kayit Bulunamadi..." << endl;

	oku.close();
}

void KayitArama()
{
	
	ifstream oku("servis.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);
	int kayits=oku.tellg()/sizeof(cihaz);

cout <<"Aranan Takip Noyu Giriniz"<< endl;
char aranan_no[80];
cin>> aranan_no;
 		
	if(kayits>0)
	{
		for(int i=0; i<kayits;i++)
		{
			
			oku.seekg(i*sizeof(cihaz));
			oku.read((char*)&cihaz, sizeof(cihaz));
			
			if(strcmp(cihaz.takip_no,aranan_no)==0)
			{
			cout <<  "Bulunan Cihazin Bilgileri"<< endl;
			cout << "Musteri Adi: "<< cihaz.musteri_ad <<endl ;
			cout << "Cihaz Modeli: "<< cihaz.cihaz_model <<endl ;
			cout << "Takip No: "<< cihaz.takip_no <<endl ;
			
			if(cihaz.durum=='t' || cihaz.durum=='T')
			cout << "Durum: TAMIRDE " <<endl ;
			else if(cihaz.durum=='b' || cihaz.durum=='B')
			cout << "Durum: BITTI " <<endl ;
		    }
		}
		
		
	}
	else
	cout << "Kayit Bulunamadi..." << endl;

	oku.close();
}

void KayitSil()
{
	 char silinecek_no[80];
     char secim= ' ';
     bool var=false;
     
    ifstream oku("servis.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);

	int kayitsayisi=oku.tellg()/sizeof(cihaz);
	
     cout<<"Kaydini Sileceginiz Takip No Giriniz : ";
     cin>>silinecek_no;

     for(int i=0;i<kayitsayisi;i++)
     {
            oku.seekg(i*sizeof(cihaz));
			oku.read((char*)&cihaz, sizeof(cihaz));
			
     if(strcmp(cihaz.takip_no,silinecek_no)==0)
       {
                 cout<<endl;
                 cout<<"Kayit Bilgisi";
                 cout<<"\nMusteri : "<<cihaz.musteri_ad;
                  cout<<"\nModel : "<<cihaz.cihaz_model<<endl;
                   cout<<"\nNo : "<<cihaz.takip_no;
                 cout<<"\nDurum [T/B]: ";
                 if(cihaz.durum=='t'||cihaz.durum=='T')
                 cout<<"Tamirde";
                 if(cihaz.durum=='b'||cihaz.durum=='B')
                 cout<<"Bitti";
                
          	 				  
                 cout<<"\n\nSilmek Istediginiz Kayit Bu Mu? [E/H] : ";
                  secim=getche();
             if(secim == 'H' || secim == 'h')
               {      
			    Servis y_cihaz;
                ofstream y_dosya("Yedek.dat",ios::app|ios::binary);
                
                strcpy(y_cihaz.musteri_ad,cihaz.musteri_ad);
                strcpy(y_cihaz.cihaz_model,cihaz.cihaz_model);
                strcpy(y_cihaz.takip_no,cihaz.takip_no);
                cihaz.durum=y_cihaz.durum;
                        
                y_dosya.write((char*)&cihaz, sizeof(cihaz));
                y_dosya.close();
               }
             if(secim=='e'||secim=='E')
               {
   			    	var=true;
   		 	   }
        }
             else
             {
              Servis y_cihaz;
              ofstream y_dosya("Yedek.dat",ios::app|ios::binary);
              
              strcpy(y_cihaz.musteri_ad,cihaz.musteri_ad);
              strcpy(y_cihaz.cihaz_model,cihaz.cihaz_model);
              strcpy(y_cihaz.takip_no,cihaz.takip_no);
              cihaz.durum=y_cihaz.durum;
                        
              y_dosya.write((char*)&cihaz, sizeof(cihaz));
              y_dosya.close();
             }
     }
    oku.close();
    if(var)
    {
               remove("servis.dat");
               rename("Yedek.dat","servis.dat");
               cout<<"\n Kayit Silindi"<<endl;
    }
    else
    {
               remove("Yedek.dat");
               cout<<"\n Kayit Bulunamadi veya Silinmedi"<<endl;                  
    }
	
	
}

void KayitDuzenle()
{
	 char duzenlenecek_no[80];
     char secim= ' ';
     bool var=false;
     
    ifstream oku("servis.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);

	int kayitsayisi=oku.tellg()/sizeof(cihaz);
		
     cout<<"Duzenleyeceginiz Takip No Giriniz : ";
     cin>>duzenlenecek_no;

     for(int i=0;i<kayitsayisi;i++)
     {
            oku.seekg(i*sizeof(cihaz));
			oku.read((char*)&cihaz, sizeof(cihaz));
			
     		if(strcmp(cihaz.takip_no,duzenlenecek_no)==0)
     		  {
     		  	
                 cout<<endl;
                 cout<<"Kayit Bilgisi";
                 cout<<"\nMusteri : "<<cihaz.musteri_ad;
                 cout<<"\nModel : "<<cihaz.cihaz_model<<endl;
                 cout<<"\nNo : "<<cihaz.takip_no;
                 cout<<"\nDurum [T/B]: ";
                 if(cihaz.durum=='t'||cihaz.durum=='T')
                 cout<<"Tamirde";
                 if(cihaz.durum=='b'||cihaz.durum=='B')
                 cout<<"Bitti";
                 
                  cout<<"\n\nDuzeltmek Istediginiz Kayit Bu Mu? [E/H] : ";
                  secim=getche();
                  if(secim == 'E' || secim == 'e')
                  {
                      	var=true;
                         ofstream dosya("Yedek.dat",ios::app|ios::binary);
                         cout << "\nYeni Musteri Ad Giriniz" << endl;
						cin>> cihaz.musteri_ad;
						cout << "Yeni Cihaz Modeli Giriniz" << endl;
						cin>> cihaz.cihaz_model;
						cout << "Yeni Takip No Giriniz" << endl;
						cin>> cihaz.takip_no;
						cout << "Yeni Durum Giriniz (T/B)" << endl;
						cihaz.durum=getche();
						cout << endl;
		  
                         dosya.write((char*)&cihaz, sizeof(cihaz));
                         dosya.close();
            	  }
            	 else
                 	{
                         Servis y_cihaz;
                         ofstream y_dosya;
                         y_dosya.open("Yedek.dat",ios::app|ios::binary);
                         
                     	 strcpy(y_cihaz.musteri_ad,cihaz.musteri_ad);
            			 strcpy(y_cihaz.cihaz_model,cihaz.cihaz_model);
            			 strcpy(y_cihaz.takip_no,cihaz.takip_no);
             			  y_cihaz.durum=cihaz.durum;
                         
             			 y_dosya.write((char*)&y_cihaz, sizeof(y_cihaz));
                         y_dosya.close();
                    }
     }
 }
    oku.close();
    if(var)
    {
               remove("servis.dat");
               rename("Yedek.dat","servis.dat");
               cout<<"\nKayit Duzeltildi."<<endl;
    }
    else
    {
               remove("Yedek.dat");
               cout<<"\nKayit Bulunamadi"<<endl;                  
    }

}
