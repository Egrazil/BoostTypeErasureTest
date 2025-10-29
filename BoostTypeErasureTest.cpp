/*
 * A test of boost::type_erasure
 *
 * To Run:
 * download the boost library and change this projects
 * "Additional Include Directories" to .../boost_x_xx_x/boost/
 * where ... refers to the path to where you unzipped the library,
 * and x_xx_x is the version number of the boost library you
 * downloaded.
 * 
 * 
 */


#include <iostream>
#include <boost/type_erasure/any.hpp>
#include <boost/type_erasure/member.hpp>
#include <boost/type_erasure/concept_interface.hpp>
#include <boost/type_erasure/rebind_any.hpp>
#include <boost/type_erasure/callable.hpp>
#include <boost/type_erasure/operators.hpp>

#pragma region Setup-Concepts
namespace boost
{
BOOST_TYPE_ERASURE_MEMBER(yap)
BOOST_TYPE_ERASURE_MEMBER(member)
}

using yapper = boost::has_yap<void()>;

namespace boost::type_erasure
{
template <class T = _self>
struct bestieConcept
        : mpl::vector<
            callable<void(int)>,
            equality_comparable<T>,
            has_member<bool()>
        >
{
};
}

using some_bestie = boost::type_erasure::any<
    boost::type_erasure::bestieConcept<>,
    boost::type_erasure::_self&>;

#pragma endregion

#pragma region test_template_class
template <typename returnType, typename ownerType, typename parameter>
class Bestie
{
public:
    explicit Bestie(const std::function<returnType(ownerType&, parameter)>& functionToCall, ownerType* owner)
        : functionToCall(functionToCall)
      , owner(owner)
    {
    }

    auto operator()(parameter param) -> returnType
    {
        std::cout << "bestie called function overload \n";
        return functionToCall(*owner, param);
    }

    auto operator ==(const Bestie& other) const
    {
        std::cout << "compared besties" << "\n";
        return true;
    }

    auto member() const
    {
        std::cout << "called member function of bestie" << '\n';
        return false;
    }

private:
    std::function<returnType(ownerType&, parameter)> functionToCall;
    ownerType* owner{nullptr};
};

#pragma endregion


#pragma region other_classes_to_test_with
class Entity
{
public:
    auto work(int num)
    {
        std::cout << "Entity did work with num = " << num << "\n";
    }
};

class James
{
public:
    auto yap() { std::cout << "Hi, I'm " << name << "\n"; }

private:
    std::string name{"James"};
};

class Kathy
{
public:
    auto yap() { std::cout << "Hi, I'm " << name << "!" << "\n"; }

private:
    std::string name{"Kathy"};
};
#pragma endregion

template <typename P>
auto connect(std::function<void(P&, int)> func, P* owner)
{
    Bestie<void, P, int> tempBestie{func, owner};
}

#pragma region main
auto main(int argc, char* argv[]) -> int
{
    using std::cout;
    auto myJames = James();
    auto myKathy = Kathy();
    cout << "////// printing direct objects //////\n";
    myJames.yap();
    myKathy.yap();
    cout << "////// printing type erased objects //////\n";
    using boost::type_erasure::any;
    using boost::type_erasure::_self;
    any<yapper, _self&> pal(myJames);
    any<yapper, _self&> buddy(myKathy);
    pal.yap();
    buddy.yap();
    cout << "///// printing container of type erased objects //////\n";
    std::vector<any<yapper, _self&>> v;
    v.push_back(pal);
    v.push_back(buddy);
    for (const auto& value : v)
    {
        value.yap();
    }

    // Lets try that with a more complicated concept,
    // one that we compose based on multiple concepts

    Entity guy;
    Bestie<void, Entity, int> myBestie{&Entity::work, &guy};

    // Try using overloaded function operator, and receiving values
    myBestie(5);

    
    some_bestie myBestieWrapped{myBestie};

    // Now try using overloaded function operator and recieiving values
    // with boost::type_erasure::any
    myBestieWrapped(5);
    some_bestie myBestieWrappedCopy{myBestie};

    // now try the equality operator
    cout << (myBestieWrapped == myBestieWrappedCopy) << "\n";

    // now try calling the member we setup
    myBestieWrapped.member();


    // try passing into a termplate function
    connect<Entity>(&Entity::work, &guy);


    return -1;
}

#pragma endregion
