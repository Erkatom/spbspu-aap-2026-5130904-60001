#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"

namespace
{
  void scaleCompositeFromPoint(ignashev::CompositeShape& composite, const ignashev::point_t& origin, double factor)
  {
    const ignashev::rectangle_t before = composite.getFrameRect();
    composite.move(origin);
    const ignashev::rectangle_t at_origin = composite.getFrameRect();
    composite.scale(factor);
    const double dx = (before.pos.x - at_origin.pos.x) * factor;
    const double dy = (before.pos.y - at_origin.pos.y) * factor;
    composite.move(dx, dy);
  }

  void printRect(std::ostream& out, const ignashev::rectangle_t& rect)
  {
    out << "width: " << rect.width << ", height: " << rect.height;
    out << ", center: (" << rect.pos.x << ", " << rect.pos.y << ")";
  }

  void printCompositeReport(std::ostream& out, const ignashev::CompositeShape& composite)
  {
    for (size_t i = 0; i < composite.size(); ++i)
    {
      out << "Shape " << (i + 1) << " area: " << composite.get(i).getArea() << ", frame: ";
      printRect(out, composite.get(i).getFrameRect());
      out << '\n';
    }
    out << "Total area: " << composite.getArea() << '\n';
    out << "Overall frame: ";
    printRect(out, composite.getFrameRect());
    out << '\n';
  }
}

int main()
{
  ignashev::CompositeShape composite;
  try
  {
    const double rect_width = 4.0;
    const double rect_height = 6.0;
    const ignashev::point_t rect_pos{1.0, 2.0};
    composite.append(ignashev::Rectangle(rect_width, rect_height, rect_pos));

    const ignashev::rectangle_t raw_rect{2.0, 8.0, ignashev::point_t{-3.0, 1.0}};
    composite.append(ignashev::Rectangle(raw_rect));

    const ignashev::point_t tri_a{0.0, 0.0};
    const ignashev::point_t tri_b{4.0, 0.0};
    const ignashev::point_t tri_c{0.0, 3.0};
    composite.append(ignashev::Triangle(tri_a, tri_b, tri_c));

    const size_t poly_size = 4;
    const ignashev::point_t poly_a{0.0, 0.0};
    const ignashev::point_t poly_b{4.0, 0.0};
    const ignashev::point_t poly_c{4.0, 4.0};
    const ignashev::point_t poly_d{0.0, 4.0};
    const ignashev::point_t poly_pts[poly_size] = {poly_a, poly_b, poly_c, poly_d};
    composite.append(ignashev::Polygon(poly_pts, poly_size));
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  std::cout << "Before scaling:\n";
  printCompositeReport(std::cout, composite);

  ignashev::point_t origin{0.0, 0.0};
  double factor = 0.0;
  if (!(std::cin >> origin.x >> origin.y >> factor) || (factor <= 0.0))
  {
    std::cerr << "Invalid scaling parameters\n";
    return 1;
  }

  try
  {
    scaleCompositeFromPoint(composite, origin, factor);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  std::cout << "After scaling:\n";
  printCompositeReport(std::cout, composite);

  return 0;
}
