// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "VehicleDataUpdate.generated.h"

USTRUCT(BlueprintType)
struct FVehicleDataUpdateData {
	GENERATED_BODY()
	FName Provider;
	FName Name;
	FTransform Position;
	double speed;
	double accel;
	int signals;
	FName VehicleClass;
	FVector BoundingBox;

	// Raw esmini coordinates (meters, right-handed) — used by ROS2Manager
	// to publish ADORe-native topics without going through the UE cm/left-hand transform.
	float RawX = 0.0f;
	float RawY = 0.0f;
	float RawZ = 0.0f;

	// Heading and velocity components derived from esmini state
	float HeadingRad = 0.0f;    // state.h (yaw, rad)
	float Vx = 0.0f;            // speed * cos(heading)
	float Vy = 0.0f;            // speed * sin(heading)
	float SteeringAngle = 0.0f; // not available from esmini, always 0

	// Object identity and classification from esmini
	int32 ObjectId = -1;
	int32 ObjectType = 0;       // esmini objectType: 1=Vehicle, 2=Pedestrian, 3=MiscObject
	int32 ObjectCategory = 0;   // esmini objectCategory: 0=Car, 6=Bicycle, ...
	float Timestamp = 0.0f;     // esmini state.timestamp (simulation time, seconds)
};

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UVehicleDataUpdate : public UInterface
{
	GENERATED_BODY()
};

/**
 *
 */
class GEMSTAR_INTERFACES_API IVehicleDataUpdate
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "GEMSTAR")
	void VehicleDataUpdate(FVehicleDataUpdateData& data);
};
