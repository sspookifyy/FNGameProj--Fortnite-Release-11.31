// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Importer.h"

#include "PhysicsEngine/PhysicsAsset.h"

class UPhysicsConstraintTemplate;
class USkeletalMesh;

class UPhysicsAssetImporter : public IImporter {
public:
	UPhysicsAssetImporter(const FString& FileName, const FString& FilePath, const TSharedPtr<FJsonObject>& JsonObject, UPackage* Package, UPackage* OutermostPkg, const TArray<TSharedPtr<FJsonValue>>& AllJsonObjects) :
		IImporter(FileName, FilePath, JsonObject, Package, OutermostPkg, AllJsonObjects) {
	}

	virtual bool ImportData() override;

private:
	USkeletalMesh* FindPreviewMesh(UPhysicsAsset* PhysicsAsset) const;
	TSharedPtr<FJsonObject> FindExportByReference(const TSharedPtr<FJsonObject>& Reference) const;
	TSharedPtr<FJsonObject> CopyWithoutPhysicsArrays(const TSharedPtr<FJsonObject>& Properties) const;
};