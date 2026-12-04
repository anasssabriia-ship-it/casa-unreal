#include "CasaDetailsUrbains.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/DecalComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Misc/CommandLine.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

namespace
{
	constexpr float CASE_DETAILS_M = 50.f;

	const TCHAR* CheminsBateaux[] = {
		TEXT("/Game/Sketchfab/Boats/SM_SM_Riva.SM_SM_Riva"),
		TEXT("/Game/Sketchfab/Boats/SM_SM_Sailboat.SM_SM_Sailboat"),
		TEXT("/Game/Sketchfab/Boats/SM_SM_Yacht.SM_SM_Yacht"),
		TEXT("/Game/Sketchfab/Boats/SM_SM_YachtB.SM_SM_YachtB")
	};

	const TCHAR* CheminsProps[] = {
		TEXT("/Game/Sketchfab/Street2/SM_Manhole0.SM_Manhole0"),
		TEXT("/Game/Sketchfab/Street2/SM_Manhole1.SM_Manhole1"),
		TEXT("/Game/Sketchfab/Street2/SM_Manhole2.SM_Manhole2"),
		TEXT("/Game/Sketchfab/Street2/SM_Manhole3.SM_Manhole3"),
		TEXT("/Game/Sketchfab/Street2/SM_StormDrainScan.SM_StormDrainScan"),
		TEXT("/Game/Sketchfab/Street2/SM_TrashCanCity.SM_TrashCanCity"),
		TEXT("/Game/Sketchfab/Street2/SM_DumpsterBig.SM_DumpsterBig"),
		TEXT("/Game/Sketchfab/Cafe/SM_SM_CafeTableSet.SM_SM_CafeTableSet"),
		TEXT("/Game/Sketchfab/CafeUmbrella/CafeUmbrella/StaticMeshes/CafeUmbrella.CafeUmbrella"),
		TEXT("/Game/Sketchfab/Street/SM_SM_CoffeeCart.SM_SM_CoffeeCart"),
		TEXT("/Game/Sketchfab/Street/SM_SM_HotDogCart.SM_SM_HotDogCart"),
		TEXT("/Game/Sketchfab/Street/SM_SM_IceCreamCart.SM_SM_IceCreamCart")
	};

	const TCHAR* CheminsDecals[] = {
		TEXT("/Game/Decals/MI_Decal_Tactile.MI_Decal_Tactile"),
		TEXT("/Game/Decals/MI_Decal_Leaking012A.MI_Decal_Leaking012A"),
		TEXT("/Game/Decals/MI_Decal_Leaking016A.MI_Decal_Leaking016A"),
		TEXT("/Game/Decals/MI_Decal_Leaking017A.MI_Decal_Leaking017A"),
		TEXT("/Game/Decals/MI_Decal_Leaking019A.MI_Decal_Leaking019A"),
		TEXT("/Game/Decals/MI_Decal_WallGrime.MI_Decal_WallGrime"),
		TEXT("/Game/Decals/MI_Decal_ChewingGum001.MI_Decal_ChewingGum001"),
		TEXT("/Game/Decals/MI_Decal_Graffiti00.MI_Decal_Graffiti00"),
		TEXT("/Game/Decals/MI_Decal_Graffiti01.MI_Decal_Graffiti01"),
		TEXT("/Game/Decals/MI_Decal_Graffiti03.MI_Decal_Graffiti03"),
		TEXT("/Game/Decals/MI_Decal_Graffiti04.MI_Decal_Graffiti04"),
		TEXT("/Game/Decals/MI_Decal_Graffiti05.MI_Decal_Graffiti05"),
		TEXT("/Game/Decals/MI_Decal_Graffiti06.MI_Decal_Graffiti06"),
		TEXT("/Game/Decals/MI_Decal_Graffiti07.MI_Decal_Graffiti07"),
		TEXT("/Game/Decals/MI_Decal_Graffiti08.MI_Decal_Graffiti08"),
		TEXT("/Game/Decals/MI_Decal_Graffiti09.MI_Decal_Graffiti09"),
		TEXT("/Game/Decals/MI_Decal_Graffiti10.MI_Decal_Graffiti10"),
		TEXT("/Game/Decals/MI_Decal_Graffiti11.MI_Decal_Graffiti11"),
		TEXT("/Game/Decals/MI_Decal_Graffiti12.MI_Decal_Graffiti12"),
		TEXT("/Game/Decals/MI_Decal_Graffiti13.MI_Decal_Graffiti13"),
		TEXT("/Game/Decals/MI_Decal_Graffiti14.MI_Decal_Graffiti14"),
		TEXT("/Game/Decals/MI_Decal_Graffiti15.MI_Decal_Graffiti15"),
		TEXT("/Game/Decals/MI_Decal_Mural0.MI_Decal_Mural0"),
		TEXT("/Game/Decals/MI_Decal_Mural1.MI_Decal_Mural1"),
		TEXT("/Game/Decals/MI_Decal_Mural2.MI_Decal_Mural2")
	};
}

ACasaDetailsUrbains::ACasaDetailsUrbains()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.f;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RacineDetails"));
	RootComponent->SetMobility(EComponentMobility::Static);
}

void ACasaDetailsUrbains::BeginPlay()
{
	Super::BeginPlay();
	if (FParse::Param(FCommandLine::Get(), TEXT("CasaSansDetails")))
	{
		SetActorTickEnabled(false);
		return;
	}

	int32 OkBateaux = 0, OkProps = 0, OkDecals = 0;
	for (const TCHAR* P : CheminsBateaux)
	{
		UStaticMesh* M = LoadObject<UStaticMesh>(nullptr, P);
		MeshesBateaux.Add(M);
		BasBateaux.Add(M ? float(M->GetBoundingBox().Min.Z) : 0.f);
		if (M) ++OkBateaux;
	}
	for (const TCHAR* P : CheminsProps)
	{
		UStaticMesh* M = LoadObject<UStaticMesh>(nullptr, P);
		MeshesProps.Add(M);
		BasProps.Add(M ? float(M->GetBoundingBox().Min.Z) : 0.f);
		if (M) ++OkProps;
	}
	for (const TCHAR* P : CheminsDecals)
	{
		UMaterialInterface* Mat = LoadObject<UMaterialInterface>(nullptr, P);
		MatsDecals.Add(Mat);
		if (Mat) ++OkDecals;
	}

	if (!ChargerJson())
	{
		UE_LOG(LogTemp, Warning, TEXT("[details] Donnees/details_urbains.json absent ou invalide"));
		SetActorTickEnabled(false);
		return;
	}

	InitialiserBateaux();
	UE_LOG(LogTemp, Display, TEXT("[details] pret : bateaux=%d/%d (%d poses), props=%d/%d (%d plans), decals=%d/%d (%d plans), cases=%d"),
		OkBateaux, UE_ARRAY_COUNT(CheminsBateaux), Bateaux.Num(),
		OkProps, UE_ARRAY_COUNT(CheminsProps), PropsData.Num(),
		OkDecals, UE_ARRAY_COUNT(CheminsDecals), DecalsData.Num(),
		ToutesCases.Num());
}

bool ACasaDetailsUrbains::ChargerJson()
{
	FString Texte;
	TSharedPtr<FJsonObject> J;
	const FString Chemin = FPaths::ProjectDir() / TEXT("Donnees/details_urbains.json");
	if (!FFileHelper::LoadFileToString(Texte, *Chemin) ||
		!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texte), J) || !J.IsValid())
	{
		return false;
	}

	const TArray<TSharedPtr<FJsonValue>>* Arr = nullptr;
	if (J->TryGetArrayField(TEXT("bateaux"), Arr))
	{
		for (const auto& V : *Arr)
		{
			const TArray<TSharedPtr<FJsonValue>>* A = nullptr;
			if (!V->TryGetArray(A) || A->Num() < 7) continue;
			FBateau B;
			B.Type = int32((*A)[0]->AsNumber());
			B.BasePos = FVector((*A)[1]->AsNumber(), (*A)[2]->AsNumber(), (*A)[3]->AsNumber());
			B.Yaw = float((*A)[4]->AsNumber());
			B.Scale = float((*A)[5]->AsNumber());
			B.Phase = float((*A)[6]->AsNumber());
			if (MeshesBateaux.IsValidIndex(B.Type) && MeshesBateaux[B.Type]) Bateaux.Add(B);
		}
	}

	if (J->TryGetArrayField(TEXT("props"), Arr))
	{
		for (const auto& V : *Arr)
		{
			const TArray<TSharedPtr<FJsonValue>>* A = nullptr;
			if (!V->TryGetArray(A) || A->Num() < 7) continue;
			FPropData P;
			P.Type = int32((*A)[0]->AsNumber());
			P.Pos = FVector((*A)[1]->AsNumber(), (*A)[2]->AsNumber(), (*A)[3]->AsNumber());
			P.Yaw = float((*A)[4]->AsNumber());
			P.Scale = float((*A)[5]->AsNumber());
			P.bSnapSol = (*A)[6]->AsNumber() > 0.5;
			if (!MeshesProps.IsValidIndex(P.Type) || !MeshesProps[P.Type]) continue;
			const int64 K = Cle(FMath::FloorToInt(P.Pos.X / 100.f / CASE_DETAILS_M), FMath::FloorToInt(P.Pos.Y / 100.f / CASE_DETAILS_M));
			GrilleProps.FindOrAdd(K).Add(PropsData.Add(P));
			ToutesCases.Add(K);
		}
	}

	if (J->TryGetArrayField(TEXT("decals"), Arr))
	{
		for (const auto& V : *Arr)
		{
			const TArray<TSharedPtr<FJsonValue>>* A = nullptr;
			if (!V->TryGetArray(A) || A->Num() < 10) continue;
			FDecalData D;
			D.Mat = int32((*A)[0]->AsNumber());
			D.Pos = FVector((*A)[1]->AsNumber(), (*A)[2]->AsNumber(), (*A)[3]->AsNumber());
			D.Rot = FRotator(float((*A)[4]->AsNumber()), float((*A)[5]->AsNumber()), 0.f);
			D.Taille = FVector(float((*A)[6]->AsNumber()), float((*A)[7]->AsNumber()), float((*A)[8]->AsNumber()));
			D.bSnapSol = (*A)[9]->AsNumber() > 0.5;
			if (!MatsDecals.IsValidIndex(D.Mat) || !MatsDecals[D.Mat]) continue;
			const int64 K = Cle(FMath::FloorToInt(D.Pos.X / 100.f / CASE_DETAILS_M), FMath::FloorToInt(D.Pos.Y / 100.f / CASE_DETAILS_M));
			GrilleDecals.FindOrAdd(K).Add(DecalsData.Add(D));
			ToutesCases.Add(K);
		}
	}

	return Bateaux.Num() > 0 || PropsData.Num() > 0 || DecalsData.Num() > 0;
}

void ACasaDetailsUrbains::InitialiserBateaux()
{
	IsmBateaux.Init(nullptr, MeshesBateaux.Num());
	TArray<TArray<FTransform>> ParType;
	ParType.SetNum(MeshesBateaux.Num());
	for (const FBateau& B : Bateaux)
	{
		const float TirantEau = (B.Type == 3) ? 85.f : (B.Type == 2 ? 60.f : (B.Type == 0 ? 58.f : 42.f));
		const FVector P(B.BasePos.X, B.BasePos.Y, B.BasePos.Z - BasBateaux[B.Type] * B.Scale - TirantEau);
		ParType[B.Type].Emplace(FRotator(0.f, B.Yaw, 0.f), P, FVector(B.Scale));
	}
	for (int32 t = 0; t < MeshesBateaux.Num(); ++t)
	{
		if (!MeshesBateaux[t] || ParType[t].IsEmpty()) continue;
		UInstancedStaticMeshComponent* ISM = NewObject<UInstancedStaticMeshComponent>(this);
		ISM->SetStaticMesh(MeshesBateaux[t]);
		ISM->SetMobility(EComponentMobility::Movable);
		ISM->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		ISM->SetCastShadow(true);
		ISM->SetCullDistances(0, 350000); // visibles a 3.5 km le long de la cote
		ISM->SetupAttachment(RootComponent);
		ISM->RegisterComponent();
		ISM->AddInstances(ParType[t], false, true);
		IsmBateaux[t] = ISM;
	}
}

void ACasaDetailsUrbains::MajBateaux(float Temps)
{
	TArray<TArray<FTransform>> ParType;
	ParType.SetNum(MeshesBateaux.Num());
	for (const FBateau& B : Bateaux)
	{
		const float TirantEau = (B.Type == 3) ? 85.f : (B.Type == 2 ? 60.f : (B.Type == 0 ? 58.f : 42.f));
		const float Heave = 14.f * FMath::Sin(Temps * 1.05f + B.Phase);
		const float Roll = 2.4f * FMath::Sin(Temps * 0.85f + B.Phase * 1.3f);
		const float Pitch = 1.4f * FMath::Cos(Temps * 0.72f + B.Phase * 0.9f);
		const FVector P(B.BasePos.X, B.BasePos.Y, B.BasePos.Z - BasBateaux[B.Type] * B.Scale - TirantEau + Heave);
		ParType[B.Type].Emplace(FRotator(Pitch, B.Yaw, Roll), P, FVector(B.Scale));
	}
	for (int32 t = 0; t < IsmBateaux.Num(); ++t)
	{
		if (IsmBateaux[t] && ParType[t].Num() == IsmBateaux[t]->GetInstanceCount())
		{
			IsmBateaux[t]->BatchUpdateInstancesTransforms(0, ParType[t], true, true, false);
		}
	}
}

bool ACasaDetailsUrbains::TrouverSol(const FVector& Pos, float& OutZ) const
{
	const UWorld* W = GetWorld();
	if (!W) return false;
	FHitResult H;
	FCollisionQueryParams Q(SCENE_QUERY_STAT(CasaDetailsSol), true, this);
	const FVector Debut(Pos.X, Pos.Y, Pos.Z + 1200.f);
	const FVector Fin(Pos.X, Pos.Y, Pos.Z - 1200.f);
	if (W->LineTraceSingleByChannel(H, Debut, Fin, ECC_WorldStatic, Q) && H.ImpactNormal.Z > 0.75f)
	{
		OutZ = H.ImpactPoint.Z;
		return true;
	}
	return false;
}

void ACasaDetailsUrbains::ChargerCase(int64 K, FCaseActive& C)
{
	if (const TArray<int32>* LP = GrilleProps.Find(K))
	{
		for (int32 idx : *LP)
		{
			const FPropData& P = PropsData[idx];
			float Z = P.Pos.Z;
			if (P.bSnapSol && !TrouverSol(P.Pos, Z)) continue;
			const bool bPlaque = (P.Type <= 4); // Manholes & StormDrain : flush au sol, sans collision ni ombre
			const float DecalageZ = bPlaque ? 1.5f : 0.f;
			const FVector Loc(P.Pos.X, P.Pos.Y, Z - BasProps[P.Type] * P.Scale + DecalageZ);

			TObjectPtr<UHierarchicalInstancedStaticMeshComponent>* Ex = C.Props.Find(P.Type);
			UHierarchicalInstancedStaticMeshComponent* H = Ex ? Ex->Get() : nullptr;
			if (!H)
			{
				H = NewObject<UHierarchicalInstancedStaticMeshComponent>(this);
				H->SetStaticMesh(MeshesProps[P.Type]);
				H->SetMobility(EComponentMobility::Static);
				H->SetCollisionEnabled(bPlaque || P.Type == 8 ? ECollisionEnabled::NoCollision : ECollisionEnabled::QueryAndPhysics);
				if (!bPlaque && P.Type != 8) H->SetCollisionProfileName(TEXT("BlockAll"));
				H->SetGenerateOverlapEvents(false);
				H->SetCanEverAffectNavigation(false);
				H->SetCastShadow(!bPlaque);
				H->SetCullDistances(0, bPlaque ? 9500 : 18000);
				H->bReceivesDecals = !bPlaque;
				H->SetupAttachment(RootComponent);
				H->RegisterComponent();
				C.Props.Add(P.Type, H);
			}
			H->AddInstance(FTransform(FRotator(0.f, P.Yaw, 0.f), Loc, FVector(P.Scale)), true);
			++TotalPropsPoses;
		}
	}

	if (const TArray<int32>* LD = GrilleDecals.Find(K))
	{
		for (int32 idx : *LD)
		{
			const FDecalData& D = DecalsData[idx];
			float Z = D.Pos.Z;
			if (D.bSnapSol && !TrouverSol(D.Pos, Z)) continue;
			UDecalComponent* DC = NewObject<UDecalComponent>(this);
			DC->SetDecalMaterial(MatsDecals[D.Mat]);
			DC->DecalSize = D.Taille;
			DC->SetFadeScreenSize(0.002f);
			DC->SortOrder = (D.Mat == 0) ? 2 : 1; // Tactile au-dessus du sol
			DC->SetupAttachment(RootComponent);
			DC->RegisterComponent();
			DC->SetWorldLocationAndRotation(FVector(D.Pos.X, D.Pos.Y, Z), D.Rot);
			C.Decals.Add(DC);
			++TotalDecalsPoses;
		}
	}
}

void ACasaDetailsUrbains::OublierCase(FCaseActive& C)
{
	for (auto& KV : C.Props) if (IsValid(KV.Value)) KV.Value->DestroyComponent();
	for (UDecalComponent* D : C.Decals) if (IsValid(D)) D->DestroyComponent();
	C.Props.Reset();
	C.Decals.Reset();
}

void ACasaDetailsUrbains::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// 1. Animation houle douce des bateaux (20 Hz, 4 batch updates max)
	if (Bateaux.Num() > 0)
	{
		AccumBateaux += DeltaSeconds;
		if (AccumBateaux >= 0.05f)
		{
			AccumBateaux = 0.f;
			MajBateaux(float(GetWorld()->GetTimeSeconds()));
		}
	}

	// 2. Streaming spatial 1 case par image autour de la camera
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC || ToutesCases.IsEmpty()) return;
	FVector Vue; FRotator Cap;
	PC->GetPlayerViewPoint(Vue, Cap);

	for (auto It = CasesActives.CreateIterator(); It; ++It)
	{
		const int32 X = int32(It.Key() >> 32), Y = int32(It.Key() & 0xffffffff);
		const FVector2D Centre((X + 0.5f) * CASE_DETAILS_M * 100.f, (Y + 0.5f) * CASE_DETAILS_M * 100.f);
		if (FVector2D::Distance(Centre, FVector2D(Vue)) > RayonOubli * 100.f)
		{
			OublierCase(It.Value());
			It.RemoveCurrent();
		}
	}

	const int32 CX = FMath::FloorToInt(Vue.X / 100.f / CASE_DETAILS_M);
	const int32 CY = FMath::FloorToInt(Vue.Y / 100.f / CASE_DETAILS_M);
	const int32 R = FMath::CeilToInt(RayonProps / CASE_DETAILS_M);
	int64 Meilleure = 0; float Dmin = TNumericLimits<float>::Max(); bool bTrouve = false;
	for (int32 dx = -R; dx <= R; ++dx)
	{
		for (int32 dy = -R; dy <= R; ++dy)
		{
			const int64 K = Cle(CX + dx, CY + dy);
			if (!ToutesCases.Contains(K) || CasesActives.Contains(K)) continue;
			const FVector2D Centre((CX + dx + 0.5f) * CASE_DETAILS_M * 100.f, (CY + dy + 0.5f) * CASE_DETAILS_M * 100.f);
			const float D = FVector2D::Distance(Centre, FVector2D(Vue));
			if (D > RayonProps * 100.f) continue;
			if (D < Dmin) { Dmin = D; Meilleure = K; bTrouve = true; }
		}
	}
	if (bTrouve)
	{
		ChargerCase(Meilleure, CasesActives.Add(Meilleure));
	}
}
