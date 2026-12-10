/**
 * Author: Ulf Lundstrom
 * Date: 2009-04-07
 * License: CC0
 * Source: My geometric reasoning
 * Description: Returns the shortest distance on the sphere with radius radius between the points
 * with azimuthal angles (longitude) p1 ($\phi_1$) and p2 ($\phi_2$) from x axis and zenith angles
 * (latitude) t1 ($\theta_1$) and t2 ($\theta_2$) from z axis (0 = north pole). All angles measured
 * in radians. The algorithm starts by converting the spherical coordinates to cartesian coordinates
 * so if that is what you have you can use only the two last rows. dx*radius is then the difference
 * between the two points in the x direction and d*radius is the total distance between the points.
 * Status: tested on kattis:airlinehub
 */
#pragma once

double spherical_distance(
	double p1, double t1, double p2, double t2, double radius) {
	double dx = sin(t2) * cos(p2) - sin(t1) * cos(p1);
	double dy = sin(t2) * sin(p2) - sin(t1) * sin(p1);
	double dz = cos(t2) - cos(t1);
	double d = sqrt(dx * dx + dy * dy + dz * dz);
	return radius * 2 * asin(d / 2);
}
