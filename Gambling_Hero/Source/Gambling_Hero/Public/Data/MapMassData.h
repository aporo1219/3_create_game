// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Other/MassType.h"
#include "MapMassData.generated.h"

UCLASS(BlueprintType)
class GAMBLING_HERO_API UMapMassData : public UObject
{
    GENERATED_BODY()

protected:
    // マスの識別ID
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Map")
    int32 m_MassID{ -1 };

    // マスの種類
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Map")
    EMapMassType m_MassType = EMapMassType::NONE;

    // 階層
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Map")
    int32 m_Floor{ 0 };

    // 次に移動できるマス
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Map")
    TArray<int32> m_NextMassIDs;

    // UI上の表示位置
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Map")
    FVector2D m_Position = FVector2D::ZeroVector;

    //敵の出現数
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "Map")
    int32 m_EnemyNum{ 0 };

public:
    //変数取得関数
    UFUNCTION(BlueprintPure, Category = "Map")
    int32 GetMassID() const
    {
        return m_MassID;
    };
    UFUNCTION(BlueprintPure, Category = "Map")
    EMapMassType GetMassType() const
    {
        return m_MassType;
    };
    UFUNCTION(BlueprintPure, Category = "Map")
    int32 GetFloor()   const
    {
        return m_Floor;
    };
    UFUNCTION(BlueprintPure, Category = "Map")
    TArray<int32> GetMassIDs() const
    {
        return m_NextMassIDs;
    };
    UFUNCTION(BlueprintPure, Category = "Map")
    FVector2D GetMassPos() const
    {
        return m_Position;
    };
    UFUNCTION(BlueprintPure,Category = "Map")
    int32 GetEnemyNum() const { return m_EnemyNum; };

    //変数設定関数

    void SetMassID(int32 _ID)
    {
        m_MassID = _ID;
    }

    void SetMassType(EMapMassType _Type)
    {
        m_MassType = _Type;
    }

    void SetFloor(int32 _Floor)
    {
        m_Floor = _Floor;
    }

    void SetMapMassIDs(const TArray<int32>& _NextMass)
    {
        m_NextMassIDs = _NextMass;
    };

    void SetPosition(FVector2D _Pos)
        { m_Position = _Pos; };

    void SetEnemyNum(int32 _Num)
    {
        m_EnemyNum = _Num;
    };
};