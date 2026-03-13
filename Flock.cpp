
#include "Flock.h"

#include <cstdlib>
#include <cmath>
#include <iostream>


void Flock::update(double deltaTime, Vec3 wind) {

	//Creates a vector which stores the new velocities
	std::vector<Vec3> newVelocities;

	//Scalar Values for each opeation
	float seperationScalar = 0.25f; //As goes up goes away from other birds more
	float alignmentScalar = 1.0f; //Val from 0 - 1 | as goes up more aligned, as goes down less aligned
	float cohesionScalar = 1.0f;
	float maxSpeed = 2.0f;
	float maxNeighborRadius = 5.0f;
	float minNeighborRadius = 0.00001f; //If birds are too close together skips calculation or else velocity will explode
	float jitter = 0.02f;
	Vec3 centerOfWorld(0.0f, 0.0f, 0.0f);
	float boundary = 35.0f;
	float steerStrength = 1.0f;

	//Cycles through each bird and does seperation, alignment, and cohesion calculations
	for (int i = 0; i < birds.size(); i++) {
		Vec3 sepVelo(0, 0, 0);
		Vec3 sumOfVelocities(0, 0, 0);
		Vec3 sumOfPositions(0, 0, 0);
		int count = 0;

		for (int q = 0; q < birds.size(); q++) {

			//Checks
			if (q == i) continue;
			Vec3 dPos = birds[i].position - birds[q].position;//Difference in position
			float len = dPos.length();
			if (len > maxNeighborRadius) continue; //Difference in position is greater than radius skip 
			if (len < minNeighborRadius) continue; //Difference in position is too smal

			//Increments birds included in calculations || Used for computing average
			count++;

			//Formula for calculating seperation, alingment, cohesion
			sepVelo = sepVelo + dPos * (1.0f / (len * len * len)) * seperationScalar;//Seperation
			sumOfVelocities = sumOfVelocities + birds[q].velocity; 	//Alignment
			sumOfPositions = sumOfPositions + birds[q].position; //Cohesion

		}

		//Initialize variables
		Vec3 currentPos = birds[i].position; //Sets bird i current position
		Vec3 currentVelo = birds[i].velocity; //Sets bird i current velo
		Vec3 newVelo = currentVelo; //Creates a new velo and sets it to current velo at the moment

		//Checks
		if (count > 0) { //If no birds were used there is no point in calculating || also avoids div by 0

			//Alignment calculations
			Vec3 veloAvg = sumOfVelocities * static_cast<float>(1.0f / count);
			Vec3 alignVelo = (veloAvg - currentVelo) * alignmentScalar;

			//Cohesion calculations
			Vec3 center = sumOfPositions * static_cast<float>(1.0f / count);
			Vec3 cohesionVelo = (center - currentPos) * cohesionScalar;

			//Calculates Jitter
			Vec3 jitterVelo = Vec3(((rand() % 100) - 50) * jitter, ((rand() % 100) - 50) * jitter, ((rand() % 100) - 50) * jitter);

			//Calculates Steering Force if Approaching a Boundary
			Vec3 offsetFromCenterWorld = centerOfWorld - currentPos;
			Vec3 correctionVelo(0, 0, 0);
			if (currentPos.length() > boundary) {
				correctionVelo = (offsetFromCenterWorld * steerStrength).normalized() * currentVelo.length();
			}

			//Sets new velo
			newVelo = newVelo + (sepVelo + alignVelo + cohesionVelo + jitterVelo + wind + correctionVelo) * deltaTime;
			if (newVelo.length() > maxSpeed) newVelo = newVelo.normalized() * maxSpeed; //If new velo is greater than max speed, limit it
		}

		//Adds newVelo to newVelocities Vector
		newVelocities.push_back(newVelo);

	}

	//Makes bird's velocitiy equal the new velocity vector and updates birds position
	for (int i = 0; i < birds.size(); i++) {
		birds[i].velocity = newVelocities[i];
		birds[i].update(deltaTime);
	}
} 

