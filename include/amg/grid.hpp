#pragma once
/**
 * @file grid.hpp
 * @brief Uniform Cartesian grid on a rectangle
 *
 * Convention:
 *  - nx, ny are the number of intervals in x and y, so hx = (x1 - x0) / nx, hy = (y1 - y0) / ny.
 *  - Nodes are (i, j) with i = 0..nx, j = 0..ny; coordinates x(i) = x0 + i*hx, y(j) = y0 + j*hy.
 *  - Unknowns are the interior nodes only, i = 1..nx-1, j = 1..ny-1: (nx-1)*(ny-1) of them.
 *  - Interior nodes are numbered lexicographically:  k = (j-1)*(nx-1) + (i-1).
 */

#include "amg/problem.hpp"
#include "amg/types.hpp"

#include <utility>

namespace amg {

class Grid {
  public:
    Grid(Rect domain, Index nx, Index ny)
        : domain_(domain), nx_(nx), ny_(ny), hx_((domain.x1 - domain.x0) / nx),
          hy_((domain.y1 - domain.y0) / ny) {}

    Index nx() const { return nx_; }
    Index ny() const { return ny_; }
    Real hx() const { return hx_; }
    Real hy() const { return hy_; }
    const Rect& domain() const { return domain_; }

    Real x(Index i) const { return domain_.x0 + i * hx_; }
    Real y(Index j) const { return domain_.y0 + j * hy_; }

    Index num_unknowns() const { return (nx_ - 1) * (ny_ - 1); }
    Index num_nodes() const { return (nx_ + 1) * (ny_ + 1); }

    bool is_interior(Index i, Index j) const { return i > 0 && i < nx_ && j > 0 && j < ny_; }

    Index index(Index i, Index j) const { return (j - 1) * (nx_ - 1) + (i - 1); }

    std::pair<Index, Index> node(Index k) const { return {k % (nx_ - 1) + 1, k / (nx_ - 1) + 1}; }

  private:
    Rect domain_;
    Index nx_, ny_;
    Real hx_, hy_;
};

} // namespace amg
