// Copyright Epic Games, Inc. All Rights Reserved.

#include "Importers/PhysicsAssetImporter.h"

#include "ContentBrowserModule.h"
#include "AssetData.h"
#include "Engine/SkeletalMesh.h"
#include "IContentBrowserSingleton.h"
#include "PhysicsEngine/BodySetup.h"
#include "PhysicsEngine/PhysicsConstraintTemplate.h"

bool UPhysicsAssetImporter::ImportData() {
	try {
		const TSharedPtr<FJsonObject> Properties = JsonObject->GetObjectField(TEXT("Properties"));
		if (!Properties.IsValid()) {
			return false;
		}

		UPhysicsAsset* PhysicsAsset = NewObject<UPhysicsAsset>(Package, UPhysicsAsset::StaticClass(), *FileName, RF_Public | RF_Standalone);
		if (!PhysicsAsset) {
			return false;
		}

		HandleAssetCreation(PhysicsAsset);

		/* SkeletalBodySetups ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
		const FString BodyArrayName = Properties->HasField(TEXT("SkeletalBodySetups")) ? TEXT("SkeletalBodySetups") : TEXT("BodySetup");
		const TArray<TSharedPtr<FJsonValue>>* BodyReferences = nullptr;
		if (Properties->TryGetArrayField(BodyArrayName, BodyReferences) && BodyReferences) {
			for (const TSharedPtr<FJsonValue>& BodyValue : *BodyReferences) {
				const TSharedPtr<FJsonObject> BodyReference = BodyValue.IsValid() ? BodyValue->AsObject() : nullptr;
				if (!BodyReference.IsValid()) {
					continue;
				}

				const TSharedPtr<FJsonObject> BodyExport = FindExportByReference(BodyReference);
				if (!BodyExport.IsValid() || !BodyExport->HasField(TEXT("Properties"))) {
					continue;
				}

				const TSharedPtr<FJsonObject> BodyProperties = BodyExport->GetObjectField(TEXT("Properties"));

				FString BoneNameString;
				if (!BodyProperties->TryGetStringField(TEXT("BoneName"), BoneNameString)) {
					continue;
				}

				FString ExportNameString;
				if (!BodyExport->TryGetStringField(TEXT("Name"), ExportNameString)) {
					ExportNameString = FString::Printf(TEXT("SkeletalBodySetup_%s"), *BoneNameString);
				}

				const FName BoneName(*BoneNameString);
				const FName ExportName(*ExportNameString);

				USkeletalBodySetup* BodySetup = NewObject<USkeletalBodySetup>(PhysicsAsset, ExportName, RF_Transactional);
				if (!BodySetup) {
					continue;
				}

				BodySetup->BoneName = BoneName;
				GetObjectSerializer()->DeserializeObjectProperties(BodyProperties, BodySetup);
				PhysicsAsset->SkeletalBodySetups.Add(BodySetup);
			}
		}

		/* For caching. IMPORTANT! DO NOT REMOVE! */
		PhysicsAsset->UpdateBodySetupIndexMap();
		PhysicsAsset->UpdateBoundsBodiesArray();

		/* CollisionDisableTable ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
		/* CollisionDisableTable lives at the root export level, not inside Properties. */
		const TArray<TSharedPtr<FJsonValue>>* CollisionDisableTable = nullptr;
		if (JsonObject->TryGetArrayField(TEXT("CollisionDisableTable"), CollisionDisableTable) && CollisionDisableTable) {
			for (const TSharedPtr<FJsonValue>& TableValue : *CollisionDisableTable) {
				const TSharedPtr<FJsonObject> TableObject = TableValue.IsValid() ? TableValue->AsObject() : nullptr;
				if (!TableObject.IsValid()) {
					continue;
				}

				const bool bDisabled = TableObject->GetBoolField(TEXT("Value"));
				const TSharedPtr<FJsonObject> KeyObject = TableObject->GetObjectField(TEXT("Key"));
				if (!KeyObject.IsValid()) {
					continue;
				}

				const TArray<TSharedPtr<FJsonValue>> Indices = KeyObject->GetArrayField(TEXT("Indices"));
				if (Indices.Num() < 2) {
					continue;
				}

				const int32 BodyIndexA = static_cast<int32>(Indices[0]->AsNumber());
				const int32 BodyIndexB = static_cast<int32>(Indices[1]->AsNumber());

				PhysicsAsset->CollisionDisableTable.Add(FRigidBodyIndexPair(BodyIndexA, BodyIndexB), bDisabled);
			}
		}

		/* ConstraintSetup ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
		const TArray<TSharedPtr<FJsonValue>>* ConstraintReferences = nullptr;
		if (Properties->TryGetArrayField(TEXT("ConstraintSetup"), ConstraintReferences) && ConstraintReferences) {
			for (const TSharedPtr<FJsonValue>& ConstraintValue : *ConstraintReferences) {
				const TSharedPtr<FJsonObject> ConstraintReference = ConstraintValue.IsValid() ? ConstraintValue->AsObject() : nullptr;
				if (!ConstraintReference.IsValid()) {
					continue;
				}

				const TSharedPtr<FJsonObject> ConstraintExport = FindExportByReference(ConstraintReference);
				if (!ConstraintExport.IsValid() || !ConstraintExport->HasField(TEXT("Properties"))) {
					continue;
				}

				FString ExportNameString;
				if (!ConstraintExport->TryGetStringField(TEXT("Name"), ExportNameString)) {
					ExportNameString = TEXT("PhysicsConstraintTemplate");
				}

				const FName ExportName(*ExportNameString);
				UPhysicsConstraintTemplate* ConstraintTemplate = NewObject<UPhysicsConstraintTemplate>(PhysicsAsset, ExportName, RF_Transactional);
				if (!ConstraintTemplate) {
					continue;
				}

				GetObjectSerializer()->DeserializeObjectProperties(ConstraintExport->GetObjectField(TEXT("Properties")), ConstraintTemplate);

				/* For caching. IMPORTANT! DO NOT REMOVE! */
				ConstraintTemplate->UpdateProfileInstance();
				PhysicsAsset->ConstraintSetup.Add(ConstraintTemplate);
			}
		}

		/* Remaining simple properties ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
		GetObjectSerializer()->DeserializeObjectProperties(CopyWithoutPhysicsArrays(Properties), PhysicsAsset);

		/* Preview skeletal mesh ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
		USkeletalMesh* PreviewMesh = FindPreviewMesh(PhysicsAsset);
		if (PreviewMesh) {
			PhysicsAsset->PreviewSkeletalMesh = PreviewMesh;
			PhysicsAsset->PostEditChange();
		}

		/* Finalize ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
		PhysicsAsset->Modify();
		PhysicsAsset->MarkPackageDirty();
		PhysicsAsset->UpdateBodySetupIndexMap();
		PhysicsAsset->UpdateBoundsBodiesArray();

	}
	catch (const char* Exception) {
		UE_LOG(LogJson, Error, TEXT("%s"), *FString(Exception));
		return false;
	}

	return true;
}

USkeletalMesh* UPhysicsAssetImporter::FindPreviewMesh(UPhysicsAsset* PhysicsAsset) const {
	FContentBrowserModule& ContentBrowserModule = FModuleManager::LoadModuleChecked<FContentBrowserModule>(TEXT("ContentBrowser"));
	TArray<FAssetData> SelectedAssets;
	ContentBrowserModule.Get().GetSelectedAssets(SelectedAssets);

	for (const FAssetData& AssetData : SelectedAssets) {
		if (USkeletalMesh* SelectedMesh = Cast<USkeletalMesh>(AssetData.GetAsset())) {
			return SelectedMesh;
		}
	}

	FString CleanName = FileName;
	CleanName.RemoveFromEnd(TEXT("_PhysicsAsset"));
	CleanName.RemoveFromEnd(TEXT("_Physics"));

	const FString SearchPath = FPackageName::GetLongPackagePath(Package->GetName());
	const FString ObjectPath = (SearchPath / CleanName) + TEXT(".") + CleanName;
	USkeletalMesh* SameFolderMesh = Cast<USkeletalMesh>(StaticLoadObject(USkeletalMesh::StaticClass(), nullptr, *ObjectPath));
	if (!SameFolderMesh) {
		SameFolderMesh = Cast<USkeletalMesh>(StaticLoadObject(USkeletalMesh::StaticClass(), nullptr, *(SearchPath / CleanName)));
	}

	return SameFolderMesh;
}

TSharedPtr<FJsonObject> UPhysicsAssetImporter::FindExportByReference(const TSharedPtr<FJsonObject>& Reference) const {
	if (!Reference.IsValid()) {
		return nullptr;
	}

	FString ObjectName;
	if (!Reference->TryGetStringField(TEXT("ObjectName"), ObjectName)) {
		return nullptr;
	}

	/* Parse the export name out of e.g. "SkeletalBodySetup'/Game/Foo.Bar:MyBone'" */
	FString Name = ObjectName;
	Name.Split(TEXT("'"), nullptr, &Name);
	Name.Split(TEXT(":"), nullptr, &Name);
	Name = Name.Replace(TEXT("'"), TEXT(""));
	const FName ExportName(*Name);

	for (const TSharedPtr<FJsonValue>& ExportValue : AllJsonObjects) {
		const TSharedPtr<FJsonObject> ExportObject = ExportValue.IsValid() ? ExportValue->AsObject() : nullptr;
		if (!ExportObject.IsValid()) {
			continue;
		}

		FString ExportNameStr;
		if (ExportObject->TryGetStringField(TEXT("Name"), ExportNameStr) && FName(*ExportNameStr) == ExportName) {
			return ExportObject;
		}
	}

	return nullptr;
}

TSharedPtr<FJsonObject> UPhysicsAssetImporter::CopyWithoutPhysicsArrays(const TSharedPtr<FJsonObject>& Properties) const {
	TSharedPtr<FJsonObject> Copy = MakeShareable(new FJsonObject());
	if (Properties.IsValid()) {
		Copy->Values = Properties->Values;
	}

	Copy->RemoveField(TEXT("SkeletalBodySetups"));
	Copy->RemoveField(TEXT("BodySetup"));
	Copy->RemoveField(TEXT("ConstraintSetup"));
	Copy->RemoveField(TEXT("BoundsBodies"));
	Copy->RemoveField(TEXT("ThumbnailInfo"));
	Copy->RemoveField(TEXT("CollisionDisableTable"));
	return Copy;
}