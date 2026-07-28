/******************************************************************************
 *                                                                            *
 *  Copyright (c) 2023 Ojaswa Sharma. All rights reserved.                    *
 *                                                                            *
 *  Author: Ojaswa Sharma                                                     *
 *  E-mail: ojaswa@iiitd.ac.in                                                *
 *                                                                            *
 *  This code is provided solely for the purpose of the CSE 333/533 course    *
 *  at IIIT Delhi. Unauthorized reproduction, distribution, or disclosure     *
 *  of this code, in whole or in part, without the prior written consent of   *
 *  the author is strictly prohibited.                                        *
 *                                                                            *
 *  This code is provided "as is", without warranty of any kind, express      *
 *  or implied, including but not limited to the warranties of                *
 *  merchantability, fitness for a particular purpose, and noninfringement.   *
 *                                                                            *
 ******************************************************************************/

//matrial.h
#ifndef _MATERIAL_H_
#define _MATERIAL_H_

#include "color.h"
#include "ray.h"

#include "glm/glm.hpp"
class World;
class Ray ;
class Material
{
private:
	World *world;
    Ray *incident ;
public:
	//Data

	Color color;
	double ka;//Ambient contribution
	double kd;//Diffuse constant
	double ks;//Specular constant
	double kr;//Contribution from reflection
	double kt;//Contribution from refraction
	double eta;//Coefficient of refraction
	double n;//Phong's shiny constatnt

	Material(World *w):
		world(w), color(0),
		ka(0), kd(0.0), ks(0), kr(0), kt(0),n(0), eta(0) {}
	Color shade(const Ray& incident, const bool isSolid) const;
//     glm :: vec3 reflection(const glm :: vec3 &Dir ,
//                              const glm :: vec3 &Normal ,
//                              const glm :: vec3 &Pos ,
//                              const Ray &incident ,
//                              World *world ,
//                              const double kr ,
//                              const glm :: vec3 &glm_colors) const;
};
#endif
