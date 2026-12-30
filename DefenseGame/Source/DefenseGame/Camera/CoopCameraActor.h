#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CoopCameraActor.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class DEFENSEGAME_API ACoopCameraActor : public AActor
{
	GENERATED_BODY()

public:
	ACoopCameraActor();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* SharedCamera;

	/** Isometric angle: Pitch ~ -35.264 (classic iso) or -45 to -55 (steeper action iso), Yaw 45 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coop Camera|Angle")
	FRotator IsometricRotation = FRotator(-45.0f, 45.0f, 0.0f);

	/** Closest zoom when there is 1 player or players are standing together */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coop Camera|Zoom")
	float MinArmLength = 1200.0f;

	/** Furthest zoom so the camera doesn't clip out of the map */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coop Camera|Zoom")
	float MaxArmLength = 3500.0f;

	/** Extra margin added around the distance between the two furthest players */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coop Camera|Zoom")
	float ZoomPadding = 600.0f;

	/** Higher = snappier tracking, lower = smoother trailing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coop Camera|Smoothing")
	float MoveInterpSpeed = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coop Camera|Smoothing")
	float ZoomInterpSpeed = 3.0f;
};