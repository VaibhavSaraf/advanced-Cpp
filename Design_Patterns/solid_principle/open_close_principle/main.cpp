#include <iostream>
#include <string>
#include <vector>

namespace vs
{
    enum Size
    {
        small,
        medium,
        large
    };

    enum Color
    {
        red,
        orange,
        green
    };

    struct Product
    {
        std::string name;
        Size size;
        Color color;

        Product(std::string name, Size size, Color color) : color{color}, size{size}, name{name} {}
    };

    class ProductFilter
    {
        typedef std::vector<Product *> Items;

        Items by_color(Items items, Color color)
        {
            Items result;
            for (const auto &i : items)
            {
                if (i->color == color)
                    result.push_back(i);
            }
            return result;
        }

        Items by_color(Items items, Size size)
        {
            Items result;
            for (const auto &i : items)
            {
                if (i->size == size)
                    result.push_back(i);
            }
            return result;
        }

        Items by_color_and_size(Items items, Color color, Size size)
        {
            Items result;
            for (const auto &i : items)
            {
                if (i->size == size && i->color == color)
                    result.push_back(i);
            }
            return result;
        }

        // if we want to add new filter then we need to add to this class which vilote open close principle.
        // open for extention close for modification
    };

    // to fix this we made seperate class called as filter which will take template arg to support all data types
    
    template <class T>
    struct Specification
    {
        virtual ~Specification() = default;
        virtual bool is_satisfied(T *item) const = 0;
    };

    template <class T>
    struct Filter
    {
        virtual std::vector<T *> filter(std::vector<T *> items, Specification<T> &spec) = 0;
    };

    template <class T>
    struct AndSpecification
    {
        AndSpecification<T> operator&&(const Specification<T> &first, const Specification<T> &second)
        {
            retun{first, second};
        }
    };

    typedef std::vector<Product *> Items;
    struct BetterFilter : Filter<Product>
    {
        Items filter(Items items, Specification<Product> &spec)
        
        
        Items result;
        

    };

}

int main()
{
    vs::Product apple("apple", vs::Size::small, vs::Color::green);
    vs::Product table("table", vs::Size::medium, vs::Color::red);
    vs::Product tree("tree", vs::Size::large, vs::Color::red);

    return 0;
}