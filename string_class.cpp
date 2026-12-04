#include<iostream>
size_t strlen(const char *);
char * strcpy(char *, const char *);
char * strcat(char *, const char *);
using namespace std;
class String{
        char *s;
        size_t len;
        friend size_t strlen(const char *);
        friend char * strcpy(char *, const char *);
        friend char * strcat(char *, const char *);
        friend ostream& operator <<(ostream&, const String&);
        friend istream& operator >>(istream&, String&);
        friend String &strcpy(String &, const String &);
        friend String &strncpy(String &, const String &, const size_t);
        friend int strcmp(const String &, const String &);
        friend int strncmp(const String &, const String &, const size_t);
        friend String &strcat(String &, const String &);
        friend String &strncat(String &, const String &, const size_t);
        friend String &strrev(String &);
        friend String &strupr(String &);
        friend String &strlwr(String &);
        friend long int strchr(const String &, char);
        friend long int strrchr(const String &, char);
        friend long int strstr(const String &, const char *);

        friend size_t strlen(String &);
        public:
        String(){
                s = nullptr;
                len = 0;
        }
        String(const char *str){
                len = strlen(str);
                s = new char[len + 1];
                strcpy(s, str);
        }
        String(const String& str): len(str.len){
                s = new char [len + 1];
                strcpy(s, str.s);
        }
        String& operator =(const String& str){
                len = str.len;
                delete[] s;
                s = new char[len + 1];
                strcpy(s, str.s);
                return *this;
        }
        String operator +(const String& str){
                if(!str.s)
                        return *this;
                if(!s)
                        return str;
                String res;
                res.len = str.len + len;
                res.s = new char[res.len + 1];
                strcpy(res.s, s);
                strcat(res.s, str.s);
                return res;
        }
        char& operator [](const size_t index){
                return s[index];
        }
        bool operator >(const String &str){
                if(!str.s)
                        return true;
                if(!s)
                        return false;

                int i;
                for(i = 0; s[i] && str.s[i] && s[i] == str.s[i] ; i++);

                if(s[i] > str.s[i])
                        return  true;
                else
                        return false;
        }
        bool operator <(const String &str){
                if(!str.s)
                        return false;
                if(!s)
                        return true;

                int i;
                for(i = 0; s[i] && str.s[i] && s[i] == str.s[i] ; i++);

                if(s[i] < str.s[i])
                        return  true;
                else
                        return false;
        }
        bool operator <=(const String &str){
                if(!str.s && !s)
                        return true;
                if(!s)
                        return true;
                if(!str.s)
                        return false;
                int i;
                for(i = 0; s[i] && str.s[i] && s[i] == str.s[i] ; i++);

                if(s[i] <= str.s[i])
                        return  true;
                else
                        return false;
        }
        bool operator >=(const String &str){
                if(!str.s && !s)
                        return true;
                if(!s)
                        return false;
                if(!str.s)
                        return true;

                int i;
                for(i = 0; s[i] && str.s[i] && s[i] == str.s[i] ; i++);

                if(s[i] >= str.s[i])
                        return  true;
                else
                       return false;
        }
        bool operator ==(const String &str){
                if(!str.s && !s)
                        return true;
                if(!str.s || !s)
                        return false;
                int i;
                for(i = 0; s[i] && str.s[i] && s[i] == str.s[i] ; i++);

                if(s[i] == str.s[i])
                        return  true;
                else
                        return false;
        }
        bool operator !=(const String &str){
                if(!str.s && !s)
                        return false;
                if(!str.s || !s)
                        return true;
                int i;
                for(i = 0; s[i] && str.s[i] && s[i] == str.s[i] ; i++);

                if(s[i] != str.s[i])
                        return  true;
                else
                        return false;
        }
        bool operator !() const{
                return len == 0;
        }

        ~String(){
                if(s)
                        delete []s;
        }

};

size_t strlen(const char *src){
        int len;
        for(len = 0; src[len]; len++);
        return len;
}

char* strcpy(char *des, const char *src){
        int i;
        for(i = 0; src[i]; i++)
                des[i] = src[i];

        des[i] = '\0';
        return des;
}

char *strcat(char *des, const char *src){
        int i;
        for(i = 0; des[i]; i++);
        while(*src)
                des[i++] = *src++;
        des[i] = '\0';
        return des;
}

ostream& operator <<(ostream& cout, const String& str){
        cout << str.s ;
        return cout;
}

istream& operator >>(istream& cin, String& str){
        delete[] str.s;
        str.len = 0;
        FILE *fp = fopen("tmp", "w+");
        char ch = '\0';
        while(1){
                //scanf("%c", &ch);
                cin.get(ch);
                if(ch == '\n' || ch == ' ')
                        break;
                str.len++;
                fputc(ch, fp);
        }
        rewind(fp);
        str.s = new char[str.len + 1];
        fgets(str.s, str.len + 1, fp);
        fclose(fp);
        remove("tmp");
        return cin;
}

String &strcpy(String &des, const String &src){
        delete[] des.s;
        if(!src.s){
                des.s = nullptr;
                des.len = 0;
                return des;
        }
        des.len = src.len;
        des.s = new char [des.len + 1];
        strcpy(des.s, src.s);
        return des;
}

String &strncpy(String &des, const String &src, const size_t n){
        if(!n)
                return des;
        delete[] des.s;
        if(!src.s){
                des.s = nullptr;
                des.len = 0;
                return des;
        }
        des.len = n > src.len ? src.len : n;
        des.s = new char[des.len + 1];
        int i;
        for( i = 0; i < des.len; i++)
                des.s[i] = src.s[i];
        des.s[i] = '\0';
        return des;
}

int strcmp(const String &s1, const String &s2){
        if(!s1.s && !s2.s)
                return 0;
        if(!s1.s)
                return -s2.s[0];
        if(!s2.s)
                return s1.s[0];
        int i;
        for(i = 0; s1.s[i] && s2.s[i] && s1.s[i] == s2.s[i]; i++);

        return s1.s[i] - s2.s[i];
}
int strncmp(const String &s1, const String &s2, const size_t n){
        if(!n)
                return 0;
        if(!s1.s && !s2.s)
                return 0;
        if(!s1.s)
                return -s2.s[0];
        if(!s2.s)
                return s1.s[0];
        int i;
        for(i = 0; (i < n - 1) && s1.s[i] && s2.s[i] && s1.s[i] == s2.s[i]; i++);

        return s1.s[i] - s2.s[i];
}
String &strcat(String &des, const String &src){
        if(!src)
                return des;

        String res = des + src;
        strcpy(des, res);
        return des;
}
String &strncat(String &des, const String &src, const size_t n){
        if(!n || !src)
                return des;
        String tmp = des;
        delete []des.s;
        int len = des.len + (n > src.len ? src.len : n);
        des.s = new char[des.len + 1];
        strcpy(des, tmp);
        des.len = len;
        int i;
        for(i = 0; i < n && src.s[i]; i++)
                des.s[i + tmp.len] = src.s[i];
        des.s[i + tmp.len] = '\n';
        return des;
}

String &strrev(String &str){
        if(!str)
                return str;
        for(int i = 0, j = str.len - 1; i < j; i++, j--)
                swap(str.s[i], str.s[j]);
        return str;
}

String &strupr(String &str){
        if(!str)
                return str;
        for(int i = 0; i < str.len; i++){
                if(str.s[i] >='a' && str.s[i] <= 'z')
                        str.s[i] -= 32;
        }
        return str;
}

String &strlwr(String &str){
        if(!str)
                return str;
        for(int i = 0; i < str.len; i++)
                if(str.s[i] >= 'A' && str.s[i] <= 'Z')
                        str.s[i] += 32;
        return str;
}

long int strchr(const String &str, const char ch){
        if(!str)
                return -1;
        if(!ch)
                return str.len;
        int i;
        for(int i = 0; i < str.len; i++)
                if(str.s[i] == ch)
                        return i;
        return -1;
}

long int strrchr(const String &str, const char ch){
        if(!str)
                return -1;
        if(!ch)
                return str.len;
        int i;
        for(int i = str.len - 1; i >= 0; i--)
                if(str.s[i] == ch)
                        return i;
        return -1;

}

long int strstr(const String &str, const char *s){
        if(!str || !s)
                return -1;
        int i;
        for(i = 0; i <= str.len; i++){
                int j = 0;
                int k = i;
                while(str.s[k] == s[j] && s[j]){
                        j++;
                        k++;
                }
                if(!s[j])
                        return i;
        }
        return -1;
}

size_t strlen(String &str){
        return str.len;
}
int main(){
        String s1("HELLO"), s2("hi"), s3, s4;
//      s3 = s1 + s2;
//      cout << s3 << endl;
        //cin >> s3 >> s4;
//      cout << s3 << endl << s4 << endl;
//      cout << (s1 == s4) << endl;
//      cout << (s1 != s3) << endl; 
//      cout << (s3 > s4) << endl;
//      cout << (s3 < s4) << endl;
//      cout << (s3 >= s4) << endl;
//      cout << (s3 <= s4) << endl;
//      string s5, s6;
//      cout << s5 + s6;
//      cout << strcpy(s1 , s2);
//      cout << strrev(s1) << endl;
//      cout << s1 << endl;
//      cout << strupr(s1) << endl;
//      cout << strcat(s1, s2) << endl;
//      cout << strlen(s1) << endl;
//      cout << strlen(s2) << endl;
//      cout << strlwr(s1) << endl;
//      cout << strrchr(s1, 'L') << endl;
        cout << strstr(s1, "ELLO") << endl;

}
