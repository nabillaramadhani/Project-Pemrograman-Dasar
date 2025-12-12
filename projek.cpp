#include <bits/stdc++.h>
using namespace std;

class produk{
    public:
        string kategori;
        string nama;
        double harga;

        produk (){}
        produk (string k, string n, double h){
            kategori=k;
            nama=n;
            harga=h;
        }
};
class toko {
    private:
    vector<produk>macam_produk;

    public:
        void memuat_file(){
            ifstream in("macam_produk.txt");
            if(!in.is_open())return;

            produk p;
            while(in>>p.kategori>>p.nama>>p.harga){
                macam_produk.push_back(p);
            }
            in.close();
        }

        void tampilkan_produk(){
            cout<<"daftar produk"<<endl;
            for(int i=0;i<macam_produk.size();i++){
                cout<<i+1<<"."<<macam_produk[i].kategori<<" "<<macam_produk[i].nama<<" "<<macam_produk[i].harga<<endl;
            }
        }

        produk ambil_produk(int index){
            return macam_produk[index]; 
        }

        int macam_produk_size(){
            return macam_produk.size();
        }
};
class keranjang {
    private:
    vector<produk>barang;

    public:
        void tambah_barang(produk p){
            barang.push_back(p);
            cout<<"produk ditambahkan ke keranjang"<<endl;
        }
        void hapus_barang(int index){
            if(index>=1&&index<=barang.size()){
                barang.erase(barang.begin()+(index-1));
                cout<<"barang berhasil dihapus"<<endl;
            }
            else{
                cout<<"input tidak valid"<<endl;
            }
        }
        void tunjukkan_keranjang(){
            double total=0;
            int x,y;
            cout<<"keranjang anda: "<<endl;
            for(int i=0;i<barang.size();i++){
                cout<<i+1<<"."<<barang[i].kategori<<" "<<barang[i].nama<<" "<<barang[i].harga<<endl;
                total+=barang[i].harga;
            }
            cout<<"total belanjaan =  "<<total<<endl;
            cout<<"1.checkout\n2.hapus barang\n3.kembali ke menu\npilih: ";
            cin>>x;
            if(x==1)checkout();
            else if(x==2){
                cout<<"pilih nomor barang yang dihapus: "<<endl;
                cin>>y;
                hapus_barang(y);
            }
        }
        void checkout(){
            double total=0;
            for(auto &p : barang)total+=p.harga;
            cout<<"total belanjaan =  "<<total<<endl;
            cout<<"terima kasih sudah berbelanja di toko kami."<<endl;
            barang.clear();
        }
};
int main(){
    toko tk;
    keranjang kj;
    tk.memuat_file();
    int x, id;
    string pass;
    while(true){
        cout<<"1.lihat produk\n2.lihat keranjang\n3.keluar dari aplikasi\npilih: ";
        cin>>x;
        if(x==1){
            tk.tampilkan_produk();
            cin>>id;

            if(id >= 1 && id <= tk.macam_produk_size())
            kj.tambah_barang(tk.ambil_produk(id-1));
            else
            cout<<"input tidak valid"<<endl;
        }
        else if(x==2)kj.tunjukkan_keranjang();
        else if(x==3)break;
        else
        cout<<"input tidak valid"<<endl;
    }
    return 0;
}
