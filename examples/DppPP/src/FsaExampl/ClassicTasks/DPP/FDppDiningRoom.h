#ifndef FDPPDININGROOM_H
#define FDPPDININGROOM_H


#include "lfsaappl.h"
#include "FDppPhil.h"

class MainWindow;
class FDppMajordomo;
class FDppWriteStates;
class FDppBrain;
class pFDppWriteEat;
class FDppDiningRoom :
    public LFsaAppl
{
public:
    bool FCreationOfLinksForVariables();
    FDppDiningRoom(string strNam);
    virtual ~FDppDiningRoom(void);
//    CVar    *pVarStrArray;
    FDppPhil	*pFDppPhil_First{nullptr};      //	философ справа (на взгляд сидящего)
    CVar	*pVarOp{nullptr};			// переменная-операция

    String cstrConfBricks{"1,5,4,15,6,"};	//	строка описания массива данных
    bool bIfWriteStates{true};      //	протоколировать состояния объектов
    bool bIfWriteArray{true};		//	протоколировать состояние массива данных
    int nNumberOfPhilosophers{0};	//	число созданных философов
    int nOperation{0};              //  выбор режима работы "мозгов"
    bool bOkSort{false};            //  флаг завершения сортировки
    bool bSortingOder{false};       //  флаг направления сортировки (true -по возрастанию)

    int nMovesMajordomo{0};	//	количество реально осуществленных перемещений данных
    TIArrayDppPhil  IArrayDppPhil;	//	массив ссылок философов
    String qstrArray;
    FDppWriteStates *pFDppWriteStates{nullptr};	//
protected:
    int x1(); int x12();
    void y1(); void y2(); void y12();

    vector<int> vintVectorOfBricks;	//	массив данных
};

#endif // FDPPDININGROOM_H
