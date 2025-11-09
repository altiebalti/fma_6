int globalVar = 10;

class MyClass {
    int memberVar;
    
public:
    void method() {
        int localInMethod = 5; // 1
        
        if (localInMethod > 0) {
            int x = 10; // 2
        }
        
        for (int i = 0; i < 5; i++) {
            int y = i * 2; // 3
        }
        
        {
            int blockVar = 20; // 4
        }
        {
        }
    }
};

void function1() {
    int a = 1; // 5
    int b = 2; // не 6, тому що вже є в цьому блоці локальна змінна 
    
    if (a > 0) {
        int c = 3; // 6
        
        while (c > 0) {
            int d = 4; // 7
            c--;
        }
    } else {
        int e = 5; // 8
    }
}

int main() {
    int mainVar = 100; // 9
    
    MyClass obj;
    obj.method();
    
    function1();
    
    return 0;
}