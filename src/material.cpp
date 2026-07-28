// /******************************************************************************
//  *                                                                            *
//  *  Copyright (c) 2023 Ojaswa Sharma. All rights reserved.                    *
//  *                                                                            *
//  *  Author: Ojaswa Sharma                                                     *
//  *  E-mail: ojaswa@iiitd.ac.in                                                *
//  *                                                                            *
//  *  This code is provided solely for the purpose of the CSE 333/533 course    *
//  *  at IIIT Delhi. Unauthorized reproduction, distribution, or disclosure     *
//  *  of this code, in whole or in part, without the prior written consent of   *
//  *  the author is strictly prohibited.                                        *
//  *                                                                            *
//  *  This code is provided "as is", without warranty of any kind, express      *
//  *  or implied, including but not limited to the warranties of                *
//  *  merchantability, fitness for a particular purpose, and noninfringement.   *
//  *                                                                            *
//  ******************************************************************************/

#include "world.h"
#include "material.h"
#include "glm/glm.hpp"
#include "camera.h"

Color Material::shade(const Ray& incident, const bool isSolid) const
{
    glm :: vec3 Normal = glm :: normalize(incident.getNormal());

    glm :: vec3 Dir = glm::normalize(-glm :: vec3(incident.getDirection().X() ,
                                                  incident.getDirection().Y() ,
                                                  incident.getDirection().Z()));

    glm :: vec3 Pos = glm :: vec3(incident.getPosition().X(),
                                  incident.getPosition().Y(),
                                  incident.getPosition().Z());

    glm :: vec3 Camera = glm :: normalize(glm::vec3(incident.getOrigin().X(),
                                                    incident.getOrigin().Y(),
                                                    incident.getOrigin().Z()) - Pos);

    glm :: vec3 light_ppos = glm :: vec3 (world->getLight()[0]->getPosition().X(),
                                         world->getLight()[0]->getPosition().Y(),
                                         world->getLight()[0]->getPosition().Z());

    glm :: vec3 lps(1.0f, 100.0f, 10.0f);
    glm :: vec3 view = glm :: normalize(light_ppos - Pos);
    glm :: vec3 Normal1 = Normal;
    if (glm::dot(Normal1, Dir) < 0.0f) Normal1 = -Normal1;

    float Dis_tootal = glm::length(light_ppos - Pos);

    Ray shadowRay(
        Vector3D(Pos.x, Pos.y, Pos.z),
        Vector3D(view.x, view.y, view.z)
    );
    world->firstIntersection(shadowRay);

    glm :: vec3 ambient = (float)ka * glm :: vec3 (world->getAmbient().R(),
                                                  world->getAmbient().G(),
                                                  world->getAmbient().B());
    glm :: vec3 diff =  (float)kd* glm ::vec3 (glm :: max(glm :: dot(Normal1, view), 0.0f));
    glm:: vec3 spec    = (float)ks* glm::vec3(
        glm::pow(glm::max(glm::dot(glm::reflect(-view, Normal1), Camera), 0.0f), 32.0f)
    );

    glm :: vec3 cos = glm :: vec3 (color.R(), color.G(), color.B());
    diff = diff * cos;

    if (shadowRay.didHit() && shadowRay.getParameter() < Dis_tootal)
    {
        diff = glm::vec3(0.0f);
        spec = (float)ks*glm::vec3(1.0f);
    }

    glm :: vec3 glm_colors = ambient + diff + spec;

    {
        glm::vec3 reflection = glm::reflect(-Dir, Normal1);
        Ray rRefl(Vector3D(Pos.x, Pos.y, Pos.z),
                    Vector3D(reflection.x, reflection.y, reflection.z),
                    incident.getLevel() + 1,
                    incident.getRefractiveIndex());
        Color Rc = world->shade_ray(rRefl);
        glm_colors += (float)kr * glm::vec3(Rc.R(), Rc.G(), Rc.B());
    }

    {
        float n1 = incident.getRefractiveIndex();
        float n2 = 1.0f ;

        if (glm::dot(Dir, Normal) < 0.0f) {
            n2 = (float)eta;
        } else {
            Normal = -Normal;
            n2 = 1.0f;
        }
        float _n = n2 / n1;

        if(1.0f - _n*_n*(1.0f - glm::dot(Dir, Normal)*glm::dot(Dir, Normal)) < 0.0f)
        {
            glm :: vec3 t = glm :: normalize(_n*(Dir - (glm :: dot(Dir, Normal) * Normal)) - Normal*glm::sqrt(1.0f - _n*_n*(1.0f - glm::dot(Dir, Normal)*glm::dot(Dir, Normal))));

            Ray refraction_ray_cal(Vector3D(Pos.x, Pos.y, Pos.z),
                    Vector3D(t.x, t.y, t.z),
                    incident.getLevel() + 1,
                    n2);
            Color refracted_color = world->shade_ray(refraction_ray_cal);
            glm_colors += (float)kt * glm::vec3(refracted_color.R(), refracted_color.G(), refracted_color.B());
        }
    }

    Color color = Color(glm_colors.x, glm_colors.y, glm_colors.z);
    return color;
}
