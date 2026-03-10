#include "Flock.h"
#include <cstdlib>
#include <cmath>
#include <iostream>


void Flock::update(double deltaTime) {

	//Creates a vector which stores the new velocities
	std::vector<Vec2> newVelocities;

	//Scalar Values for each opeation
	float seperationScalar = 0.01f; //As goes up goes away from other birds more
	float alignmentScalar = 10.0f; //Val from 0 - 1 | as goes up more aligned, as goes down less aligned
	float cohesionScalar = 2.0f;
	float maxSpeed = 1.0f; 
	float maxNeighborRadius = 0.1f;
	float minNeighborRadius = 0.00001f; //If birds are too close together skips calculation or else velocity will explode
	float jitter = 0.00005f;

	//Cycles through each bird and does seperation, alignment, and cohesion calculations
	for (int i = 0; i < birds.size(); i++) {
		Vec2 sepVelo(0, 0);
		Vec2 sumOfVelocities(0,0);
		Vec2 sumOfPositions(0,0);
		int count = 0;

		for (int q = 0; q < birds.size(); q++) {

			//Checks
			if (q == i) continue;
			Vec2 dPos = birds[i].position - birds[q].position;//Difference in position
			float len = dPos.length();
			if (len > maxNeighborRadius) continue; //Difference in position is greater than radius skip 
			if (len < minNeighborRadius) continue; //Difference in position is too smal

			//Increments birds included in calculations || Used for computing average
			count++; 

			//Formula for calculating seperation, alingment, cohesion
			sepVelo = sepVelo + dPos * (1.0f / (len * len )) * seperationScalar;//Seperation
			sumOfVelocities = sumOfVelocities + birds[q].velocity; 	//Alignment
			sumOfPositions = sumOfPositions + birds[q].position; //Cohesion

		}

		//Initialize variables
		Vec2 currentPos = birds[i].position; //Sets bird i current position
		Vec2 currentVelo = birds[i].velocity; //Sets bird i current velo
		Vec2 newVelo = currentVelo; //Creates a new velo and sets it to current velo at the moment

		//Checks
		if (count > 0) { //If no birds were used there is no point in calculating || also avoids div by 0

			//Alignment calculations
			Vec2 veloAvg = sumOfVelocities * static_cast<float>(1.0f / count);
			Vec2 alignVelo = (veloAvg - currentVelo) * alignmentScalar;

			//Cohesion calculations
			Vec2 center = sumOfPositions * static_cast<float>(1.0f / count);
			Vec2 cohesionVelo = (center - currentPos) * cohesionScalar;

			//Calculates Jitter
			Vec2 jitterVelo = Vec2(((rand() % 100) - 50) * jitter, ((rand() % 100) - 50) * jitter);

			//Sets new velo
			newVelo = newVelo + (sepVelo + alignVelo + cohesionVelo + jitterVelo) * deltaTime;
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

