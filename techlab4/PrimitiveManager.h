#pragma once

#include "UPrimitive.h"

struct PrimitiveManager
{
    UPrimitive** Data = nullptr;
    int Size = 0;
    int Capacity = 0;

    void Init(int initialCapacity)
    {
        Capacity = initialCapacity;
        Size = 0;
        Data = new UPrimitive * [Capacity];
        for (int i = 0; i < Capacity; ++i) Data[i] = nullptr;
    }

    void Expand()
    {
        int newCapacity = (Capacity == 0) ? 16 : Capacity * 2;
        UPrimitive** newData = new UPrimitive * [newCapacity];

        for (int i = 0; i < Size; ++i)
        {
            newData[i] = Data[i];
        }

        delete[] Data;
        Data = newData;
        Capacity = newCapacity;
    }

    void Add(UPrimitive* primitive)
    {
        if (Size >= Capacity)
        {
            Expand();
        }
        primitive->SetHandle(Size);
        Data[Size++] = primitive;
    }

    void RemovePrimitive(int index)
    {
        if (index < 0 || index >= Size) return;

        Data[Size - 1]->SetHandle(Data[index]->GetHandle());
        Data[index] = Data[Size - 1];
        Data[Size - 1] = nullptr;
        Size--;
    }

    void Release()
    {
        for (int i = 0; i < Size; ++i)
        {
            if (Data[i]) delete Data[i];
        }

        delete[] Data;
        Data = nullptr;
        Size = 0;
        Capacity = 0;
    }
};