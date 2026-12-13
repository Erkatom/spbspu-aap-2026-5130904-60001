#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/triangle.hpp"

namespace
{
  void deleteShapes(ignashev::Shape** shapes, size_t count)
  {
    if (shapes == nullptr)
    {
      return;
    }
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
  }

  double getTotalArea(const ignashev::Shape* const* shapes, size_t count)
  {
    double total = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      total += shapes[i]->getArea();
    }
    return total;
  }

  ignashev::rectangle_t getOverallFrameRect(const ignashev::Shape* const* shapes, size_t count)
  {
    const double half = 0.5;
    const ignashev::rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width * half;
    double max_x = first.pos.x + first.width * half;
    double min_y = first.pos.y - first.height * half;
    double max_y = first.pos.y + first.height * half;

    for (size_t i = 1; i < count; ++i)
    {
      const ignashev::rectangle_t current = shapes[i]->getFrameRect();
      min_x = std::min(min_x, current.pos.x - current.width * half);
      max_x = std::max(max_x, current.pos.x + current.width * half);
      min_y = std::min(min_y, current.pos.y - current.height * half);
      max_y = std::max(max_y, current.pos.y + current.height * half);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const ignashev::point_t pos{min_x + width * half, min_y + height * half};
    return ignashev::rectangle_t{width, height, pos};
  }

  void scaleShapeFromPoint(ignashev::Shape& shape, const ignashev::point_t& origin, double factor)
  {
    const ignashev::rectangle_t before = shape.getFrameRect();
    shape.move(origin);
    const ignashev::rectangle_t at_origin = shape.getFrameRect();
    shape.scale(factor);
    const double dx = (before.pos.x - at_origin.pos.x) * factor;
    const double dy = (before.pos.y - at_origin.pos.y) * factor;
    shape.move(dx, dy);
  }

  void printRect(std::ostream& out, const ignashev::rectangle_t& rect)
  {
    out << "width: " << rect.width << ", height: " << rect.height;
    out << ", center: (" << rect.pos.x << ", " << rect.pos.y << ")";
  }

  void printShapesReport(std::ostream& out, const ignashev::Shape* const* shapes, size_t count)
  {
    for (size_t i = 0; i < count; ++i)
    {
      out << "Shape " << (i + 1) << " area: " << shapes[i]->getArea() << ", frame: ";
      printRect(out, shapes[i]->getFrameRect());
      out << '\n';
    }
    out << "Total area: " << getTotalArea(shapes, count) << '\n';
    out << "Overall frame: ";
    printRect(out, getOverallFrameRect(shapes, count));
    out << '\n';
  }
}

int main()
{
  const size_t shapes_count = 4;
  ignashev::Shape** shapes = nullptr;
  try
  {
    shapes = new ignashev::Shape*[shapes_count];
    for (size_t i = 0; i < shapes_count; ++i)
    {
      shapes[i] = nullptr;
    }
    const double rect_width = 4.0;
    const double rect_height = 6.0;
    const ignashev::point_t rect_pos{1.0, 2.0};
    shapes[0] = new ignashev::Rectangle(rect_width, rect_height, rect_pos);

    const ignashev::rectangle_t raw_rect{2.0, 8.0, ignashev::point_t{-3.0, 1.0}};
    shapes[1] = new ignashev::Rectangle(raw_rect);

    const ignashev::point_t tri_a{0.0, 0.0};
    const ignashev::point_t tri_b{4.0, 0.0};
    const ignashev::point_t tri_c{0.0, 3.0};
    shapes[2] = new ignashev::Triangle(tri_a, tri_b, tri_c);

    const size_t poly_size = 4;
    const ignashev::point_t poly_a{0.0, 0.0};
    const ignashev::point_t poly_b{4.0, 0.0};
    const ignashev::point_t poly_c{4.0, 4.0};
    const ignashev::point_t poly_d{0.0, 4.0};
    const ignashev::point_t poly_pts[poly_size] = {poly_a, poly_b, poly_c, poly_d};
    shapes[3] = new ignashev::Polygon(poly_pts, poly_size);
  }
  catch (const std::exception& e)
  {
    deleteShapes(shapes, shapes_count);
    std::cerr << e.what() << '\n';
    return 1;
  }

  std::cout << "Before scaling:\n";
  printShapesReport(std::cout, shapes, shapes_count);

  ignashev::point_t origin{0.0, 0.0};
  double factor = 0.0;
  if (!(std::cin >> origin.x >> origin.y >> factor) || (factor <= 0.0))
  {
    deleteShapes(shapes, shapes_count);
    std::cerr << "Invalid scaling parameters\n";
    return 1;
  }

  try
  {
    for (size_t i = 0; i < shapes_count; ++i)
    {
      scaleShapeFromPoint(*shapes[i], origin, factor);
    }
  }
  catch (const std::exception& e)
  {
    deleteShapes(shapes, shapes_count);
    std::cerr << e.what() << '\n';
    return 1;
  }

  std::cout << "After scaling:\n";
  printShapesReport(std::cout, shapes, shapes_count);

  deleteShapes(shapes, shapes_count);
  return 0;
}
