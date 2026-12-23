#include "DefenseGamePlayerController.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"
#include "DefenseGame.h"

ADefenseGamePlayerController::ADefenseGamePlayerController()
{
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
}

void ADefenseGamePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Only set up input on local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}

		// Set up action bindings
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
		{
			// Moving (WASD)
			if (MoveAction)
			{
				EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADefenseGamePlayerController::OnMove);
			}

			// Jumping (Space)
			if (JumpAction)
			{
				EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ADefenseGamePlayerController::OnJumpStarted);
				EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ADefenseGamePlayerController::OnJumpCompleted);
			}
		}
		else
		{
			UE_LOG(LogDefenseGame, Error, TEXT("'%s' Failed to find an Enhanced Input Component!"), *GetNameSafe(this));
		}
	}
}

void ADefenseGamePlayerController::OnMove(const FInputActionValue& Value)
{
	// Input is a Vector2D (X = A/D, Y = W/S)
	FVector2D MovementVector = Value.Get<FVector2D>();

	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn != nullptr)
	{
		// Move relative to the world (standard for fixed top-down camera)
		const FVector ForwardDirection = FVector::ForwardVector; // +X
		const FVector RightDirection = FVector::RightVector;     // +Y

		ControlledPawn->AddMovementInput(ForwardDirection, MovementVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ADefenseGamePlayerController::OnJumpStarted()
{
	if (ACharacter* ControlledCharacter = Cast<ACharacter>(GetPawn()))
	{
		ControlledCharacter->Jump();
	}
}

void ADefenseGamePlayerController::OnJumpCompleted()
{
	if (ACharacter* ControlledCharacter = Cast<ACharacter>(GetPawn()))
	{
		ControlledCharacter->StopJumping();
	}
}