#include <iostream>
#include <string>
using namespace std;

struct Mahasiswa
{
    string npm;
    string nama;
    float ipk;
    Mahasiswa *left, *right;

    Mahasiswa(string n, string nm, float i)
        : npm(n), nama(nm), ipk(i), left(nullptr), right(nullptr) {}
};

Mahasiswa *insertNode(Mahasiswa *root, string npm, string nama, float ipk)
{
    if (!root)
        return new Mahasiswa(npm, nama, ipk);
    if (npm < root->npm)
        root->left = insertNode(root->left, npm, nama, ipk);
    else if (npm > root->npm)
        root->right = insertNode(root->right, npm, nama, ipk);
    else
        cout << "⚠️ NPM sudah ada!\n";
    return root;
}

Mahasiswa *findMin(Mahasiswa *root)
{
    while (root && root->left)
        root = root->left;
    return root;
}

Mahasiswa *deleteNode(Mahasiswa *root, string npm)
{
    if (!root)
        return nullptr;
    if (npm < root->npm)
        root->left = deleteNode(root->left, npm);
    else if (npm > root->npm)
        root->right = deleteNode(root->right, npm);
    else
    {
        if (!root->left && !root->right)
        {
            delete root;
            return nullptr;
        }
        else if (!root->left)
        {
            Mahasiswa *temp = root->right;
            delete root;
            return temp;
        }
        else if (!root->right)
        {
            Mahasiswa *temp = root->left;
            delete root;
            return temp;
        }
        else
        {
            Mahasiswa *succ = findMin(root->right);
            root->npm = succ->npm;
            root->nama = succ->nama;
            root->ipk = succ->ipk;
            root->right = deleteNode(root->right, succ->npm);
        }
    }
    return root;
}

void inOrder(Mahasiswa *root)
{
    if (!root)
        return;
    inOrder(root->left);
    cout << "NPM: " << root->npm
         << " | Nama: " << root->nama
         << " | IPK: " << root->ipk << endl;
    inOrder(root->right);
}

Mahasiswa *search(Mahasiswa *root, string npm)
{
    if (!root || root->npm == npm)
        return root;
    if (npm < root->npm)
        return search(root->left, npm);
    else
        return search(root->right, npm);
}

int main()
{
    Mahasiswa *root = nullptr;
    int pilih;
    string npm, nama;
    float ipk;

    do
    {
        cout << "\n=== DATA MAHASISWA (BST) ===\n";
        cout << "1. Tambah Data\n2. Hapus Data\n3. Tampilkan Data (Urut NPM)\n4. Cari Data\n5. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1)
        {
            cout << "Masukkan NPM: ";
            cin >> npm;
            cout << "Masukkan Nama: ";
            cin.ignore();
            getline(cin, nama);
            cout << "Masukkan IPK: ";
            cin >> ipk;
            root = insertNode(root, npm, nama, ipk);
        }
        else if (pilih == 2)
        {
            cout << "Masukkan NPM yang ingin dihapus: ";
            cin >> npm;
            root = deleteNode(root, npm);
        }
        else if (pilih == 3)
        {
            cout << "\nData Mahasiswa (urut NPM):\n";
            inOrder(root);
        }
        else if (pilih == 4)
        {
            cout << "Masukkan NPM yang dicari: ";
            cin >> npm;
            Mahasiswa *m = search(root, npm);
            if (m)
                cout << "Ditemukan! Nama: " << m->nama << ", IPK: " << m->ipk << endl;
            else
                cout << "Data tidak ditemukan.\n";
        }

    } while (pilih != 5);

    cout << "Program selesai.\n";
    return 0;
}
