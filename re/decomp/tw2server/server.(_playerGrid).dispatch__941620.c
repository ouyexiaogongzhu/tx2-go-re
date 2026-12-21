
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * func_941620(undefined8 *param_1)

{
  undefined8 *puVar1;
  sdword *psVar2;
  sdword sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  char cVar8;
  undefined8 *puVar9;
  int *piVar10;
  undefined8 *extraout_RCX;
  undefined8 *puVar11;
  int iVar12;
  int iVar13;
  char extraout_BL;
  char extraout_BL_00;
  int extraout_RSI;
  int iVar14;
  uint uVar15;
  undefined4 *extraout_R8;
  undefined4 *puVar16;
  int unaff_R14;
  bool bVar17;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar18 [16];
  undefined8 *puStack0000000000000008;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  while (&uStack_10 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  LOCK();
  bVar17 = *(sdword *)(puStack0000000000000008 + 2) == 0;
  if (bVar17) {
    *(sdword *)(puStack0000000000000008 + 2) = 1;
  }
  UNLOCK();
  puVar1 = puStack0000000000000008 + 2;
  if (!bVar17) {
    func_0x0047c440();
  }
  iVar14 = puStack0000000000000008[6];
  puVar16 = (undefined4 *)puStack0000000000000008[5];
  puStack0000000000000008[6] = in_XMM15_Qa;
  puStack0000000000000008[7] = in_XMM15_Qb;
  if (_runtime_writeBarrier == 0) {
    puStack0000000000000008[5] = 0;
    puVar9 = puVar1;
    puVar11 = puStack0000000000000008;
  }
  else {
    puVar9 = (undefined8 *)func_0x00465040();
    puVar11 = extraout_RCX;
    iVar14 = extraout_RSI;
    puVar16 = extraout_R8;
  }
  LOCK();
  psVar2 = (sdword *)(puVar11 + 2);
  sVar3 = *psVar2;
  *psVar2 = *psVar2 + -1;
  UNLOCK();
  if (sVar3 != 1) {
    func_0x0047c740();
    puVar9 = puVar1;
    puVar11 = puStack0000000000000008;
  }
  if (iVar14 == 0) {
    return puVar9;
  }
  iVar13 = 0;
  while( true ) {
    uVar4 = puVar16[1];
    uVar5 = *puVar16;
    cVar8 = *(char *)(puVar16 + 2);
    LOCK();
    bVar17 = *(sdword *)(puVar11 + 2) == 0;
    if (bVar17) {
      *(sdword *)(puVar11 + 2) = 1;
    }
    UNLOCK();
    if (!bVar17) {
      func_0x0047c440(puVar9);
      puVar11 = puStack0000000000000008;
    }
    piVar10 = (int *)func_0x00410600(&UNK_00c5bbe0,puVar11[3],uVar5);
    iVar6 = *piVar10;
    piVar10 = (int *)func_0x00410600(&UNK_00c5bbe0,puStack0000000000000008[3],uVar4);
    iVar7 = *piVar10;
    LOCK();
    psVar2 = (sdword *)(puStack0000000000000008 + 2);
    sVar3 = *psVar2;
    *psVar2 = *psVar2 + -1;
    UNLOCK();
    if ((sdword)(sVar3 + -1) != 0) {
      func_0x0047c740(puVar1,sVar3 + -1);
    }
    if ((((extraout_BL != '\0') && (extraout_BL_00 != '\0')) && (*(int *)(iVar6 + 0x10) != 0)) &&
       (*(int *)(*(int *)(iVar6 + 0x10) + 0x28) != 0)) {
      if (iVar7 == 0) {
        iVar12 = 0;
      }
      else {
        iVar12 = *(int *)(iVar7 + 0x28);
        if (iVar12 == 0) {
          iVar12 = *(int *)(iVar7 + 0x18);
        }
      }
      if ((sdword)iVar12 != 0) {
        if (cVar8 == '\0') {
          *(undefined1 *)(iVar7 + 0x30) = 1;
          func_0x00941ee0(puStack0000000000000008,*(undefined8 *)(iVar6 + 0x18),
                          *(undefined8 *)(iVar7 + 0x18));
          if (iVar7 == 0) {
            uVar15 = 0;
          }
          else {
            uVar15 = *(uint *)(iVar7 + 0x28);
            if (uVar15 == 0) {
              uVar15 = *(uint *)(iVar7 + 0x18);
            }
          }
          func_0x00941ce0(puStack0000000000000008,iVar6,uVar15 & 0xffffffff);
          if (iVar7 == 0) {
            iVar12 = 0;
          }
          else {
            iVar12 = *(int *)(iVar7 + 0x28);
            if (iVar12 == 0) {
              iVar12 = *(int *)(iVar7 + 0x18);
            }
          }
          uStack_10 = func_0x0040ab80(*(undefined8 *)(iVar7 + 0x50),*(undefined8 *)(iVar7 + 0x58));
          puStack_18 = &UNK_00c42c20;
          auVar18 = func_0x004cc9c0(&UNK_00cfe0e4,0x21,&puStack_18,1,1);
          func_0x00983bc0(*puStack0000000000000008,*(undefined8 *)(iVar6 + 0x10),(int)(sdword)iVar12
                          ,auVar18._0_8_,auVar18._8_8_,0xffffffffffffffff);
        }
        else {
          if (tx2_internal_config_AOIDupGuard == '\0') {
            cVar8 = '\0';
          }
          else {
            if (iVar7 == 0) {
              uVar15 = 0;
            }
            else {
              uVar15 = *(uint *)(iVar7 + 0x28);
              if (uVar15 == 0) {
                uVar15 = *(uint *)(iVar7 + 0x18);
              }
            }
            cVar8 = func_0x00941aa0(puStack0000000000000008,iVar6,uVar15 & 0xffffffff);
          }
          if (cVar8 == '\0') {
            cVar8 = func_0x00942020(puStack0000000000000008,*(undefined8 *)(iVar6 + 0x18),
                                    *(undefined8 *)(iVar7 + 0x18));
            if (cVar8 == '\0') {
              cVar8 = '\0';
            }
            else {
              cVar8 = func_0x00943f40(puStack0000000000000008,iVar7);
            }
            if (cVar8 == '\0') {
              func_0x009715e0(*puStack0000000000000008,*(undefined8 *)(iVar6 + 0x10),iVar7,1);
              if (iVar7 == 0) {
                uVar15 = 0;
              }
              else {
                uVar15 = *(uint *)(iVar7 + 0x28);
                if (uVar15 == 0) {
                  uVar15 = *(uint *)(iVar7 + 0x18);
                }
              }
              func_0x00941ba0(puStack0000000000000008,iVar6,uVar15 & 0xffffffff);
              func_0x00942120(puStack0000000000000008,uVar5,uVar4);
            }
          }
          else {
            func_0x00942120(puStack0000000000000008,uVar5,uVar4);
          }
        }
      }
    }
    iVar13 = iVar13 + 1;
    if (iVar14 <= iVar13) break;
    puVar16 = puVar16 + 3;
    puVar9 = puVar1;
    puVar11 = puStack0000000000000008;
  }
  return puStack0000000000000008;
}

