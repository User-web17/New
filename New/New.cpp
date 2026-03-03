#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    long long x;
    long long y;

    constexpr Point(long long x_, long long y_) noexcept : x(x_), y(y_) {}
};

inline long long cross(const Point& O, const Point& A, const Point& B) noexcept {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

vector<Point> jarvisHull(const vector<Point>& points) {
    const size_t n = points.size();
    if (n < 3) return points;

    size_t leftTop = 0;
    for (size_t i = 1; i < n; ++i) {
        if (points[i].x < points[leftTop].x ||
            (points[i].x == points[leftTop].x && points[i].y > points[leftTop].y)) {
            leftTop = i;
        }
    }

    vector<Point> hull;
    hull.reserve(n);

    size_t p = leftTop;
    do {
        hull.push_back(points[p]);
        size_t q = (p + 1) % n;

        for (size_t i = 0; i < n; ++i) {
            if (cross(points[p], points[q], points[i]) < 0) {
                q = i;
            }
        }

        p = q;

    } while (p != leftTop);

    return hull;
}

int main() {
   vector<Point> pts = {
        {1,1}, {2,5}, {3,3}, {5,4}, {6,1},
        {4,0}, {2,2}, {3,1}, {5,2}
    };

    auto hull = jarvisHull(pts);

    cout << "Convex Hull (starting from upper-left):\n";
    for (const auto& p : hull) {
        cout << "(" << p.x << ", " << p.y << ")\n";
    }

    return 0;
}
