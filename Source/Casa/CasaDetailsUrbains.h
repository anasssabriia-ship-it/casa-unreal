// (2026-12-03, SandbarCity P0/P1) Details urbains en streaming (HISM + Decals CC0 + Flotte cotiere animee)
// Lit Donnees/details_urbains.json au demarrage ; 0 acteur World Partition supplementaire, 0 hitch.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CasaDetailsUrbains.generated.h"

class UStaticMesh;
class UMaterialInterface;
class UHierarchicalInstancedStaticMeshComponent;
class UInstancedStaticMeshComponent;
class UDecalComponent;

UCLASS()
class CASA_API ACasaDetailsUrbains : public AActor
{
	GENERATED_BODY()
public:
	ACasaDetailsUrbains();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	struct FBateau
	{
		int32 Type = 0; // 0=Riva, 1=Sailboat, 2=Yacht, 3=YachtB
		FVector BasePos = FVector::ZeroVector;
		float Yaw = 0.f;
		float Scale = 1.f;
		float Phase = 0.f;
	};

	struct FPropData
	{
		int32 Type = 0; // 0..3 Manhole, 4 StormDrain, 5 TrashCan, 6 Dumpster, 7 CafeTable, 8 Umbrella, 9..11 Carts
		FVector Pos = FVector::ZeroVector;
		float Yaw = 0.f;
		float Scale = 1.f;
		bool bSnapSol = true;
	};

	struct FDecalData
	{
		int32 Mat = 0; // 0..24 MI_Decal_*
		FVector Pos = FVector::ZeroVector;
		FRotator Rot = FRotator::ZeroRotator;
		FVector Taille = FVector(40.f, 120.f, 120.f);
		bool bSnapSol = false;
	};

	struct FCaseActive
	{
		TMap<int32, TObjectPtr<UHierarchicalInstancedStaticMeshComponent>> Props;
		TArray<TObjectPtr<UDecalComponent>> Decals;
	};

	static int64 Cle(int32 X, int32 Y) { return (int64(X) << 32) | uint32(Y); }

	bool ChargerJson();
	void InitialiserBateaux();
	void MajBateaux(float Temps);
	void ChargerCase(int64 K, FCaseActive& C);
	void OublierCase(FCaseActive& C);
	bool TrouverSol(const FVector& Pos, float& OutZ) const;

	UPROPERTY() TArray<TObjectPtr<UStaticMesh>> MeshesBateaux;
	UPROPERTY() TArray<TObjectPtr<UStaticMesh>> MeshesProps;
	UPROPERTY() TArray<TObjectPtr<UMaterialInterface>> MatsDecals;
	UPROPERTY() TArray<TObjectPtr<UInstancedStaticMeshComponent>> IsmBateaux;

	TArray<float> BasBateaux;
	TArray<float> BasProps;
	TArray<FBateau> Bateaux;
	TArray<FPropData> PropsData;
	TArray<FDecalData> DecalsData;
	TMap<int64, TArray<int32>> GrilleProps;
	TMap<int64, TArray<int32>> GrilleDecals;
	TSet<int64> ToutesCases;
	TMap<int64, FCaseActive> CasesActives;

	float RayonProps = 165.f;
	float RayonDecals = 120.f;
	float RayonOubli = 220.f;
	float AccumBateaux = 0.f;
	int32 TotalPropsPoses = 0;
	int32 TotalDecalsPoses = 0;
};
