#include "CoopCameraActor.h"
#include "DefenseGameCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"

ACoopCameraActor::ACoopCameraActor()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(Root);
	CameraBoom->bDoCollisionTest = false; // Prevents walls from randomly snapping the zoom in
	CameraBoom->SetWorldRotation(IsometricRotation);
	CameraBoom->TargetArmLength = MinArmLength;

	SharedCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("SharedCamera"));
	SharedCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	SharedCamera->FieldOfView = 50.0f; // Flatter FOV gives a stronger isometric feel
}

void ACoopCameraActor::BeginPlay()
{
	Super::BeginPlay();

	CameraBoom->SetWorldRotation(IsometricRotation);

	// Make Player 0 use this shared camera instead of the character's built-in camera
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		PC->SetViewTarget(this);
	}
}

void ACoopCameraActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TArray<AActor*> Players;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADefenseGameCharacter::StaticClass(), Players);

	if (Players.Num() == 0)
	{
		return;
	}

	// Find the midpoint and max spread of all ADefenseGameCharacter actors
	FVector SumLocation = FVector::ZeroVector;
	FVector MinBounds(FLT_MAX);
	FVector MaxBounds(-FLT_MAX);

	for (AActor* Player : Players)
	{
		if (!Player) continue;
		const FVector Loc = Player->GetActorLocation();
		SumLocation += Loc;
		MinBounds = MinBounds.ComponentMin(Loc);
		MaxBounds = MaxBounds.ComponentMax(Loc);
	}

	const FVector TargetMidpoint = SumLocation / Players.Num();
	const float MaxSpread = FVector::Dist(MinBounds, MaxBounds);

	// Smoothly move camera anchor to the midpoint
	const FVector NewLocation = FMath::VInterpTo(GetActorLocation(), TargetMidpoint, DeltaTime, MoveInterpSpeed);
	SetActorLocation(NewLocation);

	// Smoothly adjust zoom based on player distance
	const float DesiredArmLength = FMath::Clamp(MinArmLength + (MaxSpread * 0.85f) + (Players.Num() > 1 ? ZoomPadding : 0.0f), MinArmLength, MaxArmLength);
	CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, DesiredArmLength, DeltaTime, ZoomInterpSpeed);
}