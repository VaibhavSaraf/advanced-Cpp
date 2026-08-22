/*

get()

unique_ptr<int> intPtr;

int *t  =


*/
#include <iostream>
namespace VS
{
    template <class T>
    class unique_ptr
    {
    private:
        T *ptr;

    public:
        unique_ptr()
        {
            std::cout << "VS::unique_ptr::unique_ptr() called \n";
            ptr = nullptr;
        }

        unique_ptr(const T *right)
        {
            std::cout << "VS::unique_ptr::unique_ptr(T right) called with Parameter\n";
            ptr = new T(*right);
        }

        unique_ptr(const T &right)
        {
            std::cout << "VS::unique_ptr::unique_ptr(T *right) called with Parameter\n";
            ptr = new T(right);
        }

        ~unique_ptr()
        {
            std::cout << "VS::unique_ptr::~unique_ptr called\n";
            delete ptr;
            ptr = nullptr;
        }

        T *get()
        {
            std::cout << "VS::unique_ptr::get() called\n";
            return ptr;
        }

        T& operator = (unique_ptr&& other)
        {
            
        }
    };
}