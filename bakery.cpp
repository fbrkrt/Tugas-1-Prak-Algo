#include <iostream>
#include <stdio.h>
#include <string.h>
using namespace std;

struct Roti{
	int id;
	char nama[50];
	int harga;
	int stok;
};
Roti descRoti[100];
int jumlahRoti = 0;

char namainv[100];
int hargainv = 0;
int jumlahinv = 0;
int totalinv = 0;

void menu();
void loginBaker();
void menuBaker();
void tambahMenu();
void lihatMenu();
void bubbleSort(int n);
void quickSort(int awal, int akhir);
void editMenu();
void menuBuyer();
void cariRoti();
void sqsearch(char namaroti[]);
void binsearch(char namaroti[]);
void beliRoti();
void invoice();

void bacaFile() {
	FILE *data;
	data = fopen("roti.txt", "r");
	jumlahRoti = 0;
	
	if (data == NULL) {
		data = fopen("roti.txt", "w");
		fclose(data);
		return;
	}
	while (fscanf(data, "%d %s %d %d\n", &descRoti[jumlahRoti].id, descRoti[jumlahRoti].nama, &descRoti[jumlahRoti].harga, &descRoti[jumlahRoti].stok) == 4) {
		jumlahRoti++;
	}
	fclose(data);
}

void menu() {
	int pilihan;
	do {
		system("cls");
		cout << "===============================" << endl;
		cout << "  WELCOME TO WARM LOAF BAKERY  " << endl;
		cout << "===============================" << endl;
		cout << "1. Masuk sebagai karyawan" << endl;
		cout << "2. Masuk sebagai pembeli" << endl;
		cout << "3. Logout" << endl;
		cout << "Masukkan menu: ";
		cin >> pilihan;
		
		if (pilihan == 1) {
			loginBaker();
		}
		else if (pilihan == 2) {
			menuBuyer();
		}
		else if (pilihan == 3) {
			cout << "Program selesai, terima kasih..." << endl;
			break;
		}
		else {
			cout << "Menu yang Anda pilih tidak valid." << endl;
			system("pause");
		}
	}
	while (true);
}

void loginBaker() {
	char usn[100];
	char pass[100];
	system("cls");
	cout << "===============================" << endl;
	cout << "        Halo Karyawan!		" << endl;
	cout << "Silakan login untuk melanjutkan" << endl;
	cout << "===============================" << endl;
	cout << "Masukkan Username: ";
	cin >> usn;
	cout << "Masukkan Password: ";
	cin >> pass;
	
	if (strcmp(usn, "akubaker") == 0 && strcmp(pass, "074") == 0) {
		system("cls");
		menuBaker();
	}
	else {
		cout << "Login gagal, username atau password Anda salah!" << endl;
		system("pause");
		menu();
	}
}

void menuBaker() {
	int pilihan;
	do {
		system("cls");
		cout << "===============================" << endl;
		cout << "	  WELCOME BAKER        " << endl;
		cout << "===============================" << endl;
		cout << "1. Tambah menu roti" << endl;
		cout << "2. Lihat menu roti" << endl;
		cout << "3. Edit menu roti" << endl;
		cout << "4. Logout" << endl;
		cout << "Masukkan menu: ";
		cin >> pilihan;
		
		if (pilihan == 1) {
			tambahMenu();
		}
		else if (pilihan == 2) {
			lihatMenu();
		}
		else if (pilihan == 3) {
			editMenu();
		}
		else if (pilihan == 4) {
			cout << "Terima kasih Baker, selamat beristirahat!" << endl;
			break;
		}
		else {
			cout << "Menu yang ada pilih tidak valid!" << endl;
			system("pause");
		}
	}
	while (pilihan != 4);
}

void tambahMenu() {
	bacaFile();
	int jmlroti;
	
	cin.clear();
	cin.ignore(1000, '\n');
	
	cout << "Masukkan jumlah data roti: ";
	cin >> jmlroti;
	if (jmlroti <= 0) {
		cout << "Jumlah roti harus lebih dari 0!" << endl;
		system("pause");
		return;
	}
	for (int k = 0; k < jmlroti; k++) {
		cout << "\nID roti: ";
		cin >> descRoti[jumlahRoti + k].id;
		cout << "Nama roti: ";
		cin.ignore();
		cin.getline(descRoti[jumlahRoti + k].nama, 50);
		cout << "Harga roti: ";
		cin >> descRoti[jumlahRoti + k].harga;
		cout << "Stok Roti: ";
		cin >> descRoti[jumlahRoti + k].stok;
		cout << "\n";
	}
	FILE *data = fopen("roti.txt", "a");
	if (data == NULL) {
		cout << "Gagal membuka file!" << endl;
		system("pause");
		return;
	}
	
	for (int k = 0; k < jmlroti; k++) {
		fprintf(data, "%d %s %d %d\n", descRoti[jumlahRoti + k].id, descRoti[jumlahRoti + k].nama, descRoti[jumlahRoti + k].harga, descRoti[jumlahRoti + k].stok);
	}
	fclose(data); 
		
	jumlahRoti += jmlroti;

	char pilihan;
	cout << "\nData telah tersimpan" << endl;
	cout << "Kembali ke menu? (y/n): ";
	cin >> pilihan;
	if (pilihan == 'y' || pilihan == 'Y') {
		menuBaker();
	}
	else {
		cout << "Program selesai, terima kasih..." << endl;
	}
}

void lihatMenu() {
	bacaFile();
	system("cls");
	
	if (jumlahRoti == 0) {
		cout << "Data roti tidak ada!" << endl;
		system("pause");
		return;
	}
	
	int metode;
	
	cout << "Jumlah data roti: " << jumlahRoti << endl;
	cout << "Pilih Metode Lihat:" << endl;
	cout << "1. Ascending" << endl;
	cout << "2. Descending" << endl;
	cout << "Masukkan metode: ";
	cin >> metode;
	
	Roti tempRoti[100];
	for (int i = 0; i < jumlahRoti; i++) {
		tempRoti[i] = descRoti[i];
	}
	
	if (metode == 1) {
		bubbleSort(jumlahRoti);
	}
	else if (metode == 2) {
		quickSort(0, jumlahRoti - 1);
	}
	else {
		cout << "Metode yang Anda pilih tidak valid!" << endl;
		system("pause");
		menuBaker();
		return;
	}
	
	for (int i = 0; i < jumlahRoti; i++) {
		cout << "ID Roti	: " << descRoti[i].id << endl;
		cout << "Nama Roti	: " << descRoti[i].nama << endl;
		cout << "Harga Roti	: " << descRoti[i].harga << endl;
		cout << "Stok Roti	: " << descRoti[i].stok << endl;
		cout << "\n";
	}
	
	for (int i = 0; i < jumlahRoti; i++) {
		tempRoti[i] = descRoti[i];
	}
	
	char pilihan;
	cout << "Kembali ke menu? (y/n): ";
	cin >> pilihan;
	if (pilihan == 'y' || pilihan == 'Y') {
		menuBaker();
	}
	else {
		cout << "Program selesai, terima kasih..." << endl;
	}
}

void bubbleSort(int n) {
	for (int k = 0; k < n-1; k++) {
		for (int j = 0; j < n-k-1; j++) {
			if (strcmp(descRoti[j].nama, descRoti[j + 1].nama) > 0) {
				Roti temp = descRoti[j];
				descRoti[j] = descRoti[j + 1];
				descRoti[j + 1] = temp;
			}
		}
	}
}

void quickSort(int awal, int akhir) {
	if (awal >= akhir) {
		return;
	}
	
	int i = awal;
	int j = akhir;
	char pivot[100];
	strcpy(pivot, descRoti[(awal + akhir) / 2].nama);
	
	while (i <= j) {
		while (strcmp(descRoti[i].nama, pivot) > 0) {
			i++;
		}
		while (strcmp(descRoti[j].nama, pivot) < 0) {
			j--;
		}
		if (i <= j) {
			Roti temp = descRoti[i];
			descRoti[i] = descRoti[j];
			descRoti[j] = temp;
			i++;
			j--;
		}
	}
	if (awal < j) {
		quickSort(awal, j);
	}
	if (i < akhir) {
		quickSort(i, akhir);
	}
}

void editMenu() {
	bacaFile();
	system("cls");
	
	if (jumlahRoti == 0) {
		cout << "Data roti tidak ada!" << endl;
		system("pause");
		menuBaker();
		return;
	}
	
	int idroti;
	bool ditemukan = false;
	
	cout << "Jumlah data roti: " << jumlahRoti << endl;
	cout << "Masukkan ID roti yang mau di edit: ";
	cin >> idroti;
	
	for (int i = 0; i < jumlahRoti; i++) {
		if (idroti == descRoti[i].id) {
			cout << "Data ditemukan!" << endl;
			cout << "======================" << endl;
			cout << "       Data Lama:     " << endl;
			cout << "======================" << endl;
			cout << "Nama Roti	: " << descRoti[i].nama << endl;
			cout << "Harga Roti	: " << descRoti[i].harga << endl;
			cout << "Stok Roti	: " << descRoti[i].stok << endl;
			
			cout << "======================" << endl;
			cout << "        Data Baru:    " << endl;
			cout << "======================" << endl;
			cout << "Nama Roti	: ";
			cin.ignore();
			cin.getline(descRoti[i].nama, 50);
			cout << "Harga Roti	: ";
			cin >> descRoti[i].harga;
			cout << "Stok Roti	: ";
			cin >> descRoti[i].stok;
			ditemukan = true;
			break;
		}
	}
	if (!ditemukan) {
		cout << "ID roti tidak ditemukan!" << endl;
		system("pause");
		menuBaker();
		return;
	}
	FILE *data;
	data = fopen("roti.txt", "w");
	if (data == NULL) {
		cout << "Gagal membuka file!" << endl;
		system("pause");
		return;
	}
	for (int j = 0; j < jumlahRoti; j++) {
		fprintf(data, "%d %s %d %d\n", descRoti[j].id, descRoti[j].nama, descRoti[j].harga, descRoti[j].stok);
	}
	fclose(data);

	cout << "Data roti berhasil diperbarui" << endl;
	
	char pilihan;
	cout << "Kembali ke menu? (y/n): ";
	cin >> pilihan;
	if (pilihan == 'y' || pilihan == 'Y') {
		menuBaker();
	}
	else {
		cout << "Program selesai, terima kasih..." << endl;
	}
}

void menuBuyer() {
	int pilihan;
	do {
		system("cls");
		cout << "===============================" << endl;
		cout << "	  WELCOME BUYER!        " << endl;
		cout << "===============================" << endl;
		cout << "1. Cari roti" << endl;
		cout << "2. Beli roti" << endl;
		cout << "3. Invoice roti" << endl;
		cout << "4. Logout" << endl;
		cout << "Masukkan menu: ";
		cin >> pilihan;
		
		if (pilihan == 1) {
			cariRoti();
		}
		else if (pilihan == 2) {
			beliRoti();
		}
		else if (pilihan == 3) {
			invoice();
		}
		else if (pilihan == 4) {
			cout << "Terima kasih telah berbelanja di sini! Semoga harimu menyenangkan" << endl;
			system("pause");
			break;
		}
		else {
			cout << "Menu yang Anda pilih tidak valid!" << endl;
			system("pause");
		}
	}
	while (pilihan != 4);
}

void cariRoti() {
	bacaFile();
	system("cls");
	
	if (jumlahRoti == 0) {
	cout << "Data roti tidak ada!" << endl;
	system("pause");
	menuBuyer();
	return;
	}
	
	int metode2;
	char namaroti[50], pilihan;
	
	cout << "Pilih Metode Lihat:" << endl;
	cout << "1. Sequential" << endl;
	cout << "2. Binary" << endl;
	cout << "Masukkan metode: ";
	cin >> metode2;
	
	cout << "Masukkan nama roti yang dicari: ";
	cin >> namaroti;
	
	cout << "Jumlah data roti: " << jumlahRoti << endl;
	
	if (metode2 == 1) {
		sqsearch(namaroti);
	}
	else if (metode2 == 2) {
		binsearch(namaroti);
	}
	else {
		cout << "Metode yang Anda pilih tidak valid!" << endl;
	}
	
	cout << "Kembali ke menu? (y/n): ";
	cin >> pilihan;
	if (pilihan == 'y' || pilihan == 'Y') {
		menuBuyer();
	}
	else {
		cout << "Program selesai, terima kasih..." << endl;
	}
}

void sqsearch(char namaroti[]) {
	bool ditemukan = false;
	
	for (int i = 0; i < jumlahRoti; i++) {
		if (strcmp(namaroti, descRoti[i].nama) == 0) {
			cout << "\nRoti ditemukan" << endl;
			cout << "Nama	: " << descRoti[i].nama << endl;
			cout << "Harga	: " << descRoti[i].harga << endl;
			cout << "Stok	: " << descRoti[i].stok << endl;
			ditemukan = true;
			}
		}
	if (!ditemukan) {
		cout << "\nData roti tidak ditemukan" << endl;
	}

}
	
void binsearch(char namaroti[]) {
	Roti tempRoti[100];
	
	for (int i = 0; i < jumlahRoti; i++) {
		tempRoti[i] = descRoti[i];
	}
	
	for (int i = 0; i < jumlahRoti-1; i++) {
		for (int j = 0; j < jumlahRoti - i - 1; j++) {
			if (strcmp(tempRoti[j].nama, tempRoti[j + 1].nama) > 0) {
				Roti temp = tempRoti[j];
				tempRoti[j] = tempRoti[j + 1];
				tempRoti[j+1] = temp;
			}
		}
	}
	
	int kiri = 0;
	int kanan = jumlahRoti - 1;
	bool ditemukan = false;
	
	while (kiri <= kanan) {
		int tengah = (kiri + kanan)/2;
		int hasil = strcmp(namaroti, tempRoti[tengah].nama);
		
		if (hasil == 0) {
			cout << "\nRoti ditemukan" << endl;
			cout << "Nama	: " << tempRoti[tengah].nama << endl;
			cout << "Harga	: " << tempRoti[tengah].harga << endl;
			cout << "Stok	: " << tempRoti[tengah].stok << endl;
			ditemukan = true;
			break;
		}
		else if (hasil > 0) {
			kiri = tengah + 1;
		}
		else {
			kanan = tengah -1;
		}
	}
	
	if (!ditemukan) {
		cout << "\nData roti tidak ditemukan!" << endl;
	}
}

void beliRoti() {
	bacaFile();
	system("cls");
	
	if (jumlahRoti == 0) {
		cout << "Data roti tidak ada!" << endl;
		system("pause");
		menuBuyer();
		return;
	}
	
	int idroti, jmlbeli;
	char pilihan;
	bool ditemukan = false;
	
	cout << "Masukkan ID roti yang ingin dibeli: ";
	cin >> idroti;
	
	for (int i = 0; i < jumlahRoti; i++) {
		if (idroti == descRoti[i].id) {
			ditemukan = true;
			cout << "Masukkan jumlah beli: ";
			cin >> jmlbeli;
			if (jmlbeli <= descRoti[i].stok && jmlbeli > 0) {
				strcpy(namainv, descRoti[i].nama);
				hargainv = descRoti[i].harga;
				jumlahinv = jmlbeli;
				totalinv = hargainv * jumlahinv;
				
				descRoti[i].stok -= jmlbeli;
				
				FILE *data = fopen ("roti.txt", "w");
				if (data == NULL) {
					cout << "Gagal membuka file!" << endl;
					system("pause");
					menuBuyer();
					return;
				}
				for (int i = 0; i < jumlahRoti; i++) {
					fprintf(data, "%d %s %d %d\n", descRoti[i].id, descRoti[i].nama, descRoti[i].harga, descRoti[i].stok);
				}
				fclose(data);
				
				cout << "Pembelian berhasil! Silakan pilih menu Invoice untuk mencetak struk" << endl;
			}
			else {
				cout << "Stok tidak cukup! Stok tersedia: " << descRoti[i].stok << endl;
			}
			break;
		}
	}
	if (!ditemukan) {
		cout << "ID menuy yang Anda cari tidak ditemukan." << endl;
	}
	cout << "Kembali ke menu? (y/n): ";
	cin >> pilihan;
	if (pilihan == 'y' || pilihan == 'Y') {
		menuBuyer();
	}
	else {
		cout << "Program selesai, terima kasih..." << endl;
	}
}

void invoice() {
	system("cls");
	
	if (totalinv == 0) {
		cout << "Belum ada pembelian!" << endl;
	}
	else {
	char pilihan;
	
	cout << "======== STRUK PEMBELIAN ========" << endl;
	cout << "Nama Roti	: " << namainv << endl;
	cout << "Harga		: " << hargainv << endl;
	cout << "Jumlah		: " << jumlahinv << endl;
	cout << "Total		: " << totalinv << endl;
	cout << "=================================" << endl;
	cout << "Kembali ke menu? (y/n): ";
	cin >> pilihan;
		if (pilihan == 'y' || pilihan == 'Y') {
			menuBuyer();
		}
		else {
			cout << "Program selesai, terima kasih..." << endl;
		}
	}
}

int main() {
	bacaFile();
	menu();
	return 0;
}
