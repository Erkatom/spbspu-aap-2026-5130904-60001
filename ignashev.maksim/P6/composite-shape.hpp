#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace ignashev
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void append(const Shape& shape);
    void preappend(const Shape& shape);
    void add(size_t index, const Shape& shape);

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;

    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index);
    const Shape& get(size_t index) const;

    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    size_t size() const noexcept;
    bool empty() const noexcept;

    double getArea() const;
    rectangle_t getFrameRect() const;
    void move(const point_t& pos);
    void move(double dx, double dy);
    void scale(double factor);

  private:
    Shape** shapes_;
    size_t count_;

    void swap(CompositeShape& other) noexcept;
  };
}

#endif
