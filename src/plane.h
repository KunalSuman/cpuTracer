#include "object.h"
#include "ray.h"
#include "vector3D.h"
#include "color.h"

class plane : public Object
{
    Vector3D point_a , point_b , point_c ;
    public:
        plane(const Vector3D& a, const Vector3D& b, const Vector3D& c, Material* mat) : Object(mat)
        {
            point_a = a;
            point_b = b;
            point_c = c;
            isSolid = true;
        }
        virtual bool intersect(Ray& r) const;
};
