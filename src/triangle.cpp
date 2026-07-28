#include "triangle.h"
#include "glm/glm.hpp"
#include <glm/gtc/matrix_inverse.hpp>
#include <cmath>
bool triangle::intersect(Ray& r) const
{
    Vector3D D = r.getDirection();
    Vector3D E = r.getOrigin();
    float X1 = point_a.X() - point_b.X();
    float Y1 = point_a.Y() - point_b.Y();
    float Z1 = point_a.Z() - point_b.Z();

    float X2 = point_a.X() - point_c.X();
    float Y2 = point_a.Y() - point_c.Y();
    float Z2 = point_a.Z() - point_c.Z();

    float X3 = D.X();
    float Y3 = D.Y();
    float Z3 = D.Z();

    float X_right = point_a.X() - E.X();
    float Y_right = point_a.Y() - E.Y();
    float Z_right = point_a.Z() - E.Z();

    glm::vec3 C0 = glm::vec3(X1, Y1, Z1);
    glm::vec3 C1 = glm::vec3(X2, Y2, Z2);
    glm::vec3 C2 = glm::vec3(X3, Y3, Z3);

    glm::mat3 A = glm::mat3(C0, C1, C2);
    glm::vec3 B = glm::vec3(X_right, Y_right, Z_right);

    glm::mat3 A_inv = glm::inverse(A);
    glm::vec3 result = A_inv * B;

    float b = result[0];
    float g = result[1];
    float t = result[2];

    if(b < 0 || g < 0 || (b + g) > 1 )
        return false;

    bool hit = r.setParameter(t, this);
    if(hit)
    {
        glm::vec3 normal_val = glm::normalize(glm::cross((C1 - C0) , (C2 - C0)));

        if (glm::dot(normal_val, glm::vec3(D.X(), D.Y(), D.Z())) > 0)
        normal_val = -normal_val;

        r.setNormal(normal_val);
        return true;
    }
    return false;

}
