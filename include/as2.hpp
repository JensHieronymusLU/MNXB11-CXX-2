#pragma once

#include <string>
#include <iostream>
#include <random>
#include <memory>
#include <cmath>

namespace homework
{

  // Random number generator setup
  inline std::random_device rd;
  inline std::mt19937 gen(rd());
  inline std::uniform_real_distribution<double> dist(0.0, 1.0);
  // to generate a random number between 0 and 1, use auto random_number = dist(gen);

  // Base class for entities
  // Has a implemented method getName()
  // Has a pure virtual method attack()
  // Has a pure virtual method clone() to support polymorphic copying
  // TO DO: Nothing, everything is implemented for you
  struct Entity
  {
    explicit Entity(const std::string name) : name{std::move(name)} {}
    virtual ~Entity() = default;
    virtual void attack() const = 0;
    std::string getName() const
    {
      return name;
    }

    virtual std::unique_ptr<Entity> clone() const = 0;

  protected:
    std::string name;
  };

  // as 2.1
  // Derived class Knight
  // TO DO: implement attack() and clone() and setWeapon()
  // Should have a private member variable for weapon (std::string)
  // Note: use std::make_unique in clone() and the this pointer to copy the object using chatGPT is okay for this purpose
  // The attack should use std::cout to print something like "<name> swings a <weapon>\n"
  // The setWeapon() method should set the weapon variable (the private member variable)
  class Knight : public Entity
  {
  public:
    // Constructors
    explicit Knight() : Entity("Unnamed Knight")
    {
      weapon = "fist";
    };
    explicit Knight(const std::string Name) : Entity(Name)
    {
      weapon = "fist";
    };

    // Combat
    void attack() const override
    {
      std::cout << name << " swings a " << weapon << std::endl;
    };
    void setWeapon(std::string_view arm)
    { // used chatGPT for the stringview since I wanted this to be efficient
      weapon = arm;
    };

    // Utility
    std::unique_ptr<Entity> clone() const override
    {
      return std::make_unique<Knight>(*this); // I asked chatGPT only how to have a method refer to the object itself
    };
    std::string &special()
    {
      return weapon;
    };

  private:
    std::string weapon;
  };
  // as 2.2
  // Derived class Sorcerer
  // TO DO: implement attack() and clone() and setAbility()
  // Same as the Knight class
  class Sorcerer : public Entity
  {
  public:
    // Constructors
    explicit Sorcerer() : Entity("Unnamed Sorcerer") {
                          };
    explicit Sorcerer(const std::string Name) : Entity(Name) {
                                                };

    // Combat
    void attack() const override
    {
      std::cout << name << " casts a " << ability << std::endl;
    };
    void setAbility(std::string_view arm)
    {
      ability = arm;
    };

    // Utility
    std::unique_ptr<Entity> clone() const override
    {
      return std::make_unique<Sorcerer>(*this);
    };
    std::string &special()
    {
      return ability;
    };

  private:
    std::string ability;
  };
  // as 2.3 (This is a stretch goal, hand it in, and if it does not work, you can still pass the assignment)
  // Duel class template
  // TO DO: create a struct/class called Duel that is templated by two types (T1 and T2)
  // The constructor should take two pointers (T1* and T2*)
  // The fight() method should:
  // - call attack() on both entities
  // - randomly select one of the two entities as the winner (use the random number generator above)
  // - print to std::cout "<name> wins the duel!\n"
  // - return a std::unique_ptr<Entity> to the winner (use clone() to copy the object)
  template <typename T1, typename T2>
  class Duel
  {
  public:
    Duel(T1 *a, T2 *b)
    {
      combatant_a = *a;
      combatant_b = *b;
    }
    // I wanted to have some fun with this
    auto fight()
    {
      int count{0};
      int power_a{combatant_a.special().length()};
      int power_b{combatant_b.special().length()};
      double ratio = static_cast<double>(power_a) / (power_a + power_b);

      double r;
      while (std::abs(count) < 5)
      {
        r = dist(gen);
        if (r < ratio)
        {
          count++;
          combatant_a.attack();
        }
        else if (r > ratio)
        {
          count--;
          combatant_b.attack();
        }
        else
        {
          combatant_a.attack();
          combatant_b.attack();
        }
        if (count == 0)
        {
          std::cout << "Our Combatants seem quite evenly matched!" << std::endl;
        }
      }
      if (count > 0)
      {
        std::cout << combatant_a.getName() << " wins the duel!" << std::endl;
        return combatant_a.clone();
      }
      std::cout << combatant_b.getName() << " wins the duel!" << std::endl;
      return combatant_b.clone();
    }

  private:
    T1 combatant_a;
    T2 combatant_b;
  };
} // namespace homework
