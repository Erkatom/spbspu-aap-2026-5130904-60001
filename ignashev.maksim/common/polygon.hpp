#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace ignashev
{
  class Polygon: public Shape
  {
  public:
    Polygon(const point_t* vertices, size_t count);
    Polygon(const Polygon& other);
    Polygon(Polygon&& other) noexcept;
    ~Polygon() override;

    Polygon& operator=(const Polygon& other);
    Polygon& operator=(Polygon&& other) noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    point_t* vertices_;
    size_t count_;

    point_t getCenter() const;
  };
}

#endif
