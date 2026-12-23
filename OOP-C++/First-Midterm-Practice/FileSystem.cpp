#include <iostream>
#include <cstring>
using namespace std;
enum Extension
{
    pdf,
    txt,
    exe
};
class File
{
private:
    char *ime;
    Extension ext;
    char *sopstevenik;
    int golemina;
public:
    File()
    {
        ime=nullptr;
        ext=txt;
        sopstevenik=nullptr;
        golemina=0;
    }
    File(char *ime, char *sopstevenik, int golemina, Extension ext)
    {
        this->golemina=golemina;
        this->ime=new char[strlen(ime)+1];
        strcpy(this->ime,ime);
        this->ext=ext;
        this->sopstevenik=new char[strlen(sopstevenik)+1];
        strcpy(this->sopstevenik,sopstevenik);

    }
    File(const File &f)
    {

        this->golemina=f.golemina;
        this->ime=new char[strlen(f.ime)+1];
        strcpy(this->ime,f.ime);
        this->ext=f.ext;
        this->sopstevenik=new char[strlen(f.sopstevenik)+1];
        strcpy(this->sopstevenik,f.sopstevenik);
    }
    ~File()
    {
        delete [] ime;
        delete [] sopstevenik;
    }
    File &operator=(const File &f)
    {
        if (this!=&f)
        {
            delete [] ime;
            delete [] sopstevenik;

            this->golemina=f.golemina;
            this->ime=new char[strlen(f.ime)+1];
            strcpy(this->ime,f.ime);
            this->ext=f.ext;
            this->sopstevenik=new char[strlen(f.sopstevenik)+1];
            strcpy(this->sopstevenik,f.sopstevenik);
        }
        return *this;
    }
    void print()
    {
        cout<<"File name: "<<ime;
    	if (ext==exe)
    	{
    		cout<<".exe"<<endl;
    	}

    	else if (ext==txt)
    	{
    		cout<<".txt"<<endl;
    	}
    	else
    	{
    		cout<<".pdf"<<endl;
    	}
        cout<<"File owner: "<<sopstevenik<<endl;
        cout<<"File size: "<<golemina<<endl;

    }
    bool equals(const File & that)
    {
    	return strcmp(ime,that.ime)==0 && ext==that.ext && strcmp(sopstevenik,that.sopstevenik)==0;
    }
    bool equalsType(const File & that)
    {
    	return strcmp(ime,that.ime)==0 && ext==that.ext;
    }

};
class Folder
{
private:
    char *name;
    int n;
    File *files;
public:
    Folder()
    {
        name=nullptr;
        files=nullptr;
        n=0;
    }
    Folder(char *name, int n, File *files)
    {
        this->name=new char[strlen(name)+1];
        strcpy(this->name,name);
        this->n=n;
        this->files=new File[n];
        for (int i=0; i<n; i++)
        {
            this->files[i]=files[i];
        }
    }
    Folder(const char* name)
    {
        this->name=new char[strlen(name)+1];
        strcpy(this->name,name);
        files=nullptr;
        n=0;
    }
    ~Folder()
    {
        delete [] name;
        delete [] files;
    }
    void print()
    {
        cout<<"Folder name: "<<name<<endl;
        for (int i=0; i<n; i++)
        {
            files[i].print();
        }
    }
    void remove(const File & file)
    {
        int index=-1;
        for (int i=0; i<n; i++)
        {
            if (files[i].equals(file))
            {
                index=i;
                break;
            }
        }
        if (index==-1)
        {
            return;
        }
        File *tmp=new File[n-1];
        int j=0;
        for (int i=0; i<n; i++)
        {
            if (i!=index)
            {
                tmp[j++]=files[i];
            }
        }
        delete [] files;
        files=tmp;
        n--;
    }
    void add(const File &file)
    {
        File *tmp=new File[n+1];
        for (int i=0; i<n; i++)
        {
            tmp[i]=files[i];
        }
        tmp[n]=file;
        delete [] files;
        files=tmp;
        n++;
    }
};
int main() {
	char fileName[20];
	char fileOwner[20];
	int ext;
	int fileSize;

	int testCase;
	cin >> testCase;
	if (testCase == 1) {
		cout << "======= FILE CONSTRUCTORS AND = OPERATOR =======" << endl;
		cin >> fileName;
		cin >> fileOwner;
		cin >> fileSize;
		cin >> ext;

		File created = File(fileName, fileOwner, fileSize, (Extension) ext);
		File copied = File(created);
		File assigned = created;

		cout << "======= CREATED =======" << endl;
		created.print();
		cout << endl;
        cout << "======= COPIED =======" << endl;
		copied.print();
		cout << endl;
        cout << "======= ASSIGNED =======" << endl;
		assigned.print();
	}
	else if (testCase == 2) {
		cout << "======= FILE EQUALS & EQUALS TYPE =======" << endl;
		cin >> fileName;
		cin >> fileOwner;
		cin >> fileSize;
		cin >> ext;

		File first(fileName, fileOwner, fileSize, (Extension) ext);
		first.print();

		cin >> fileName;
		cin >> fileOwner;
		cin >> fileSize;
		cin >> ext;

		File second(fileName, fileOwner, fileSize, (Extension) ext);
		second.print();

		cin >> fileName;
		cin >> fileOwner;
		cin >> fileSize;
		cin >> ext;

		File third(fileName, fileOwner, fileSize, (Extension) ext);
		third.print();

		bool equals = first.equals(second);
		cout << "FIRST EQUALS SECOND: ";
		if (equals)
			cout << "TRUE" << endl;
		else
			cout << "FALSE" << endl;

		equals = first.equals(third);
		cout << "FIRST EQUALS THIRD: ";
		if (equals)
			cout << "TRUE" << endl;
		else
			cout << "FALSE" << endl;

		bool equalsType = first.equalsType(second);
		cout << "FIRST EQUALS TYPE SECOND: ";
		if (equalsType)
			cout << "TRUE" << endl;
		else
			cout << "FALSE" << endl;

		equalsType = second.equals(third);
		cout << "SECOND EQUALS TYPE THIRD: ";
		if (equalsType)
			cout << "TRUE" << endl;
		else
			cout << "FALSE" << endl;

	}
	else if (testCase == 3) {
		cout << "======= FOLDER CONSTRUCTOR =======" << endl;
		cin >> fileName;
		Folder folder(fileName);
		folder.print();

	}
	else if (testCase == 4) {
		cout << "======= ADD FILE IN FOLDER =======" << endl;
		char name[20];
		cin >> name;
		Folder folder(name);

		int iter;
		cin >> iter;

		while (iter > 0) {
			cin >> fileName;
			cin >> fileOwner;
			cin >> fileSize;
			cin >> ext;

			File file(fileName, fileOwner, fileSize, (Extension) ext);
			folder.add(file);
			iter--;
		}
		folder.print();
	}
	else {
		cout << "======= REMOVE FILE FROM FOLDER =======" << endl;
		char name[20];
		cin >> name;
		Folder folder(name);

		int iter;
		cin >> iter;

		while (iter > 0) {
			cin >> fileName;
			cin >> fileOwner;
			cin >> fileSize;
			cin >> ext;

			File file(fileName, fileOwner, fileSize, (Extension) ext);
			folder.add(file);
			iter--;
		}
		cin >> fileName;
		cin >> fileOwner;
		cin >> fileSize;
		cin >> ext;

		File file(fileName, fileOwner, fileSize, (Extension) ext);
		folder.remove(file);
		folder.print();
	}
	return 0;
}
