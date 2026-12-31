#include <windows.h>
#include "../../Win/Para_Windows/EntradaSalidaAPI/EntradaSalidaWin.h"
#include "../../Win/FuncGeneralAPI/FuncGeneral.h"
#include "Mensajes.h"

U8 ProcesoEXE(
    char* dir_exe,
    char* comando
);
void ImprimirExcepcion(
    DWORD __EXCEPCION__
);
void Enter(void);

U8 LocTmpArch(
    U8 NuevoLoc
);
U32 Manejar1Arg(
    char **ArgV
);
U32 ManejarLosArg(
    int ArgC,
    char **ArgV
);

char *PUNTERO_ENTORNO = NULL;
char *PUNTERO_ENTORNO_PROPIO = NULL;
DWORD LONGITUD_PEDIDO = 10;
char *NOMBRE_EJECUTABLE = NULL;
U8 LOCALIZADOR __attribute__((section(".estado"))) = LOC_EN;
HANDLE HeapDelProceso;

int main(
    int argc,
    char **argv
) {
    Byte_t err = CambiarCodigoDePagina(CodPag_UTF8, CONSOLA_INPUT|CONSOLA_OUTPUT);
    if (err != 0) {
        Imprimir("error: %x", &err);
        return 1000;
    }
    HeapDelProceso = GetProcessHeap();
    if (HeapDelProceso == NULL || HeapDelProceso == INVALID_HANDLE_VALUE) {
        return 1100;
    }
    { // obtención del argumento:
        U32 i = 1;
        while (1) {
            PUNTERO_ENTORNO = (char*)HeapAlloc(HeapDelProceso, HEAP_ZERO_MEMORY, LONGITUD_PEDIDO);
            if (PUNTERO_ENTORNO == NULL) {
                return 1201000+i;
            }
            DWORD ret = GetModuleFileNameA(NULL,PUNTERO_ENTORNO,LONGITUD_PEDIDO);
            if (ret == 0) {
                HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO);
                return 1202000+i;
            } else if (ret < LONGITUD_PEDIDO) {
                break;
            } else {
                if (!HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO)) {
                    return 1203000+i;
                }
                LONGITUD_PEDIDO = ret+2;
            }
            ++i;
            if (i == 100) {
                return 1205100;
            }
        }
    }

    PUNTERO_ENTORNO_PROPIO = HeapAlloc(HeapDelProceso, HEAP_ZERO_MEMORY, LONGITUD_PEDIDO);
    if (PUNTERO_ENTORNO_PROPIO == NULL) {
        HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO);
        return 1501000;
    }
    if (
        SacarDirectorioActual(
            PUNTERO_ENTORNO,
            PUNTERO_ENTORNO_PROPIO,
            LONGITUD_PEDIDO,
            Si,
            BARRA_INVERTIDA
        ) != 0
    ) {
        HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO);
        HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO_PROPIO);
        return 1502000;
    }
    if (
        SacarDirectorioActual(
            PUNTERO_ENTORNO,
            PUNTERO_ENTORNO,
            LONGITUD_PEDIDO,
            No,
            BARRA_INVERTIDA
        ) != 0
    ) {
        HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO);
        HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO_PROPIO);
        return 1503000;
    }
    if (
        SacarDirectorioActual(
            PUNTERO_ENTORNO,
            PUNTERO_ENTORNO,
            LONGITUD_PEDIDO,
            Si,
            BARRA_INVERTIDA
        ) != 0
    ) {
        HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO);
        HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO_PROPIO);
        return 1504000;
    }

    if ((LOCALIZADOR = LocTmpArch(0)) == LOC_ERR) {
        HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO);
        HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO_PROPIO);
        return 1505000;
    }

    while (1) {
        if (argc == 1) {
            /*ejecucíon para datos de entrada al no recibir argumentos.*/
            break;
        } else if (argc == 2) {
            const char *comando = Loc(I_Ejec, LOCALIZADOR);
            if (
                NublarError16(
                    CompararBuffers(
                        argv[1],
                        comando,
                        LongitudDeTexto(argv[1]),
                        LongitudDeTexto(comando),
                        Si
                    )
                ) == INFO_CompararBuffers__NoDiferencia
            ) {
                const char *txt = Loc(I_Ms900, LOCALIZADOR);
                Escribir(txt, LongitudDeTexto(txt), NULL, CONSOLA_ERROR);
                return 3300033;
            } else {
                U32 Error = Manejar1Arg(argv);
                HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO);
                HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO_PROPIO);
                return Error;
            }
        } else {
            U32 Error = ManejarLosArg(argc, argv);
            return Error;
        }
    }

    HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO);
    HeapFree(HeapDelProceso, 0, PUNTERO_ENTORNO_PROPIO);
    return 0;
}










U32 ManejarLosArg(
    int ArgC,
    char **ArgV
) {
    U32 ITER_P = 1;
    enum ETAPAS {
        ETAPA_COMANDO_1 = 1,
        ETAPA_NOMBRE,
        ETAPA_COMANDO_2,
        ETAPA_ARGs,
        TERMINADO
    };
    U8 Etapa = ETAPA_COMANDO_1;

    while (ITER_P < ArgC) {
        if (Etapa == ETAPA_COMANDO_1 || Etapa == ETAPA_COMANDO_2) {
            const char *comando = NULL;
            if (Etapa == ETAPA_COMANDO_1) {
                comando = Loc(I_Ejec, LOCALIZADOR);
            } else {
                comando = Loc(I_Arg, LOCALIZADOR);
            }
            if (
                NublarError16(
                    CompararBuffers(
                        ArgV[ITER_P],
                        comando,
                        LongitudDeTexto(ArgV[ITER_P]),
                        LongitudDeTexto(comando),
                        Si
                    )
                ) == INFO_CompararBuffers__NoDiferencia
            ) {
                if (Etapa == ETAPA_COMANDO_1) {
                    Etapa = ETAPA_NOMBRE;
                } else {
                    Etapa = ETAPA_ARGs;
                }
            } else {
                size_t longitud = LongitudDeTexto(ArgV[ITER_P])+200;
                char *texto = HeapAlloc(HeapDelProceso, HEAP_ZERO_MEMORY, longitud);
                if (texto != NULL) {
                    ConcatenarTexto(texto, "\033[32m", longitud);
                    ConcatenarTexto(texto, Loc(I_Error, LOCALIZADOR), longitud);
                    ConcatenarTexto(texto, "\033[30m", longitud);
                    ConcatenarTexto(texto, ": ", longitud);
                    ConcatenarTexto(texto, Loc(I_Ms100, LOCALIZADOR), longitud);
                    ConcatenarTexto(texto, " ", longitud);
                    ConcatenarTexto(texto, Loc(I_Ejec, LOCALIZADOR), longitud);
                    ConcatenarTexto(texto, "\n\n", longitud);

                    Escribir(texto, LongitudDeTexto(texto), NULL, CONSOLA_ERROR);
                }
                return 2100000;
            }
        } else if (Etapa == ETAPA_NOMBRE) {
            const char *arg = ArgV[ITER_P];

            size_t LongArg = LongitudDeTexto(arg);
            size_t i = 0;
            size_t CantidadDeArg = 0;
            while (i < LongArg) {
                if (arg[i] == ' ') {
                    while (i < LongArg && arg[i] == ' ') {
                        ++i;
                    }
                    ++CantidadDeArg;
                    continue;
                } else {
                    if (arg[i] != ' ');
                    ++CantidadDeArg;
                }
                ++i;
            }
        } else if (Etapa == ETAPA_ARGs) {

        } else if (Etapa == TERMINADO) {
            break;
        }

        ++ITER_P;
    }

    if (Etapa != ETAPA_COMANDO_2) {
        if (Etapa != TERMINADO) {
            
        }
    }

    return 0;
    #undef Extender
    #undef OtroErrorDeConcat
    #undef ExtenderExt
}




U32 Manejar1Arg(
    char **ArgV
) {
    if (
        NublarError16(
            CompararBuffers(
                ArgV[1],
                "LOC",
                LongitudDeTexto(ArgV[1]),
                LongitudDeTexto("LOC"),
                Si
            )
        ) == INFO_CompararBuffers__NoDiferencia
    ) {
        char texto[100] = {0};
        ConcatenarTexto(texto, "\033[35m\0", 99);
        ConcatenarTexto(texto, Loc(I_Ayuda, LOCALIZADOR), 99);
        ConcatenarTexto(texto, "\033[0m \0", 99);
        ConcatenarTexto(texto, Loc(I_Ms301, LOCALIZADOR), 99);
        ConcatenarTexto(texto, "\n|   LOC-ES\n|   LOC-EN\n", 99);
        Imprimir(texto, NULL);
        Enter();
        return 0;
    }
    if (
        NublarError16(
            CompararBuffers(
                ArgV[1],
                "LOC-ES",
                LongitudDeTexto(ArgV[1]),
                LongitudDeTexto("LOC-ES"),
                Si
            )
        ) == INFO_CompararBuffers__NoDiferencia
    ) {
        if (LOCALIZADOR == LOC_ES) {
            Imprimir("\033[36m[Info]\033[0m Ya tiene esa localizacion.\n", NULL);
            Enter();
        }
        if (LocTmpArch(LOC_ES) == LOC_ERR) {
            return 3100000;
        }
    } else if (
        NublarError16(
            CompararBuffers(
                ArgV[1],
                "LOC-EN",
                LongitudDeTexto(ArgV[1]),
                LongitudDeTexto("LOC-EN"),
                Si
            )
        ) == INFO_CompararBuffers__NoDiferencia
    ) {
        if (LOCALIZADOR == LOC_EN) {
            Imprimir("\033[36m[Info]\033[0m It already has that location.\n\n", NULL);
            Enter();
        }
        if (LocTmpArch(LOC_EN) == LOC_ERR) {
            return 3200000;
        }
    } else if (
        NublarError16(
            CompararBuffers(
                ArgV[1],
                Loc(I_ComandoAyuda, LOCALIZADOR),
                LongitudDeTexto(ArgV[1]),
                LongitudDeTexto(Loc(I_ComandoAyuda, LOCALIZADOR)),
                Si
            )
        ) == INFO_CompararBuffers__NoDiferencia
    ) {
        const size_t longitud = 2100;
        char texto[longitud];
        LimpiarBuffer(texto, longitud);
        
        ConcatenarTexto(texto, "        \033[32m", longitud);
        ConcatenarTexto(texto, Loc(I_Autor, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\033[0m\n\n", longitud);
        ConcatenarTexto(texto, "\033[35m", longitud);
        ConcatenarTexto(texto, Loc(I_Ayuda, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\033[0m", longitud);
        ConcatenarTexto(texto, "\n", longitud);
        ConcatenarTexto(texto, Loc(I_Ms301, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\n|   LOC-ES\n|   LOC-EN\n", longitud);
        ConcatenarTexto(texto, Loc(I_Instr, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\n|   ", longitud);
        ConcatenarTexto(texto, Loc(I_Ejec, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, " ", longitud);
        ConcatenarTexto(texto, Loc(I_NombreExe, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "   ", longitud);
        ConcatenarTexto(texto, Loc(I_Arg, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, " ", longitud);
        ConcatenarTexto(texto, Loc(I_Argumentos, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\n\n", longitud);
        ConcatenarTexto(texto, Loc(I_Ms300, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\n", longitud);
        ConcatenarTexto(texto, Loc(I_Ms800, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\n\n", longitud);
        ConcatenarTexto(texto, Loc(I_Ms810, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\n\n", longitud);
        ConcatenarTexto(texto, Loc(I_Ms820, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\n\n", longitud);
        ConcatenarTexto(texto, Loc(I_Ms821, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\n\n", longitud);
        ConcatenarTexto(texto, Loc(I_Ms830, LOCALIZADOR), longitud);
        ConcatenarTexto(texto, "\n\n", longitud);
        
        Imprimir(texto, NULL);

        Enter();
        return 0;
    } else {
        size_t longitud = (LongitudDeTexto(ArgV[1])+100);
        char *texto = HeapAlloc(HeapDelProceso, HEAP_ZERO_MEMORY, longitud);
        char texto2[615] = {0};
        if (texto != NULL) {
            ConcatenarTexto(texto, "\033[31m", longitud);
            ConcatenarTexto(texto, Loc(I_Error, LOCALIZADOR), longitud);
            ConcatenarTexto(texto, " '", longitud);
            ConcatenarTexto(texto, ArgV[1], longitud);
            ConcatenarTexto(texto, "' ", longitud);
            ConcatenarTexto(texto, Loc(I_Ms400, LOCALIZADOR), longitud);
            ConcatenarTexto(texto, ".", longitud);

            ConcatenarTexto(texto2, "\n\n", 610);
            ConcatenarTexto(texto2, "\033[35m", 610);
            ConcatenarTexto(texto2, Loc(I_Ayuda, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, "\033[0m ", 610);
            ConcatenarTexto(texto2, Loc(I_Ms500, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, "\n\033[36m", 610);
            ConcatenarTexto(texto2, Loc(I_Simple, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, "\033[0m\n    ", 610);
            ConcatenarTexto(texto2, Loc(I_Loc, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, " LOC-ES | LOC-EN\n    ", 610);
            ConcatenarTexto(texto2, Loc(I_ayuda, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, " ", 610);
            ConcatenarTexto(texto2, Loc(I_ComandoAyuda, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, "\n\033[36m", 610);
            ConcatenarTexto(texto2, Loc(I_Comp, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, "\033[0m\n    ", 610);
            ConcatenarTexto(texto2, Loc(I_Instr, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, " ", 610);
            ConcatenarTexto(texto2, Loc(I_Ejec, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, " ", 610);
            ConcatenarTexto(texto2, Loc(I_NombreExe, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, "   ", 610);
            ConcatenarTexto(texto2, Loc(I_Arg, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, " ", 610);
            ConcatenarTexto(texto2, Loc(I_Argumentos, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, "\n\n\033[33m", 610);
            ConcatenarTexto(texto2, Loc(I_Ms600, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, Loc(I_Ms700, LOCALIZADOR), 610);
            ConcatenarTexto(texto2, "\033[0m\n", 610);

            Escribir(texto, LongitudDeTexto(texto), NULL, CONSOLA_ERROR);
            Imprimir(texto2, NULL);
        }
        Enter();
        return 3300000;
    }
    return 0;
}



U8 LocTmpArch(
    U8 NuevoLoc
) {
    ConcatenarTexto(PUNTERO_ENTORNO_PROPIO, "Tmp.txt", LONGITUD_PEDIDO);

    HANDLE Archivo = CreateFileA(
        PUNTERO_ENTORNO_PROPIO,
        GENERIC_READ | GENERIC_WRITE,
        0, NULL,
        OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (Archivo == INVALID_HANDLE_VALUE) {
        return LOC_ERR;
    }
    U8 Ret = LOC_ERR;
    if (NuevoLoc == 0) {
        /* Lectura */
        LARGE_INTEGER Longitud;
        if (GetFileSizeEx(Archivo, &Longitud)) {

            char *Texto = HeapAlloc(HeapDelProceso, HEAP_ZERO_MEMORY, (SIZE_T)(Longitud.QuadPart)+1);
            if (Texto != NULL) {

                DWORD Leidos;
                if (
                    ReadFile(
                        Archivo, Texto, (DWORD)Longitud.QuadPart, &Leidos, NULL
                    )
                ) {

                    size_t i = 0;
                    while (i < Leidos && Texto[i] != '\0') {
                        if (Texto[i] > 32) {
                            if (Texto[i] == LOC_ES) {
                                Ret = LOC_ES;
                            } else if (Texto[i] == LOC_EN) {
                                Ret = LOC_EN;
                            } else {
                                Ret = LOC_ERR;
                            }
                            break;
                        }
                        ++i;
                    }
                }
                HeapFree(HeapDelProceso, 0, Texto);
            }
        }
    } else {
        /* Escritura */
        char Texto[] = "       ";
        Texto[2] = NuevoLoc;
        DWORD Escritos = 0;
        if (
            WriteFile(
                Archivo, Texto, sizeof(Texto)-1,
                &Escritos, NULL
            )
        ) {
            if (Escritos == (sizeof(Texto)-1)) {
                if (SetEndOfFile(Archivo)) {Ret = 0;}
            }
        }
    }

    if (
        SacarDirectorioActual(
            PUNTERO_ENTORNO_PROPIO,
            PUNTERO_ENTORNO_PROPIO,
            LONGITUD_PEDIDO,
            Si,
            BARRA_INVERTIDA
        ) != 0
    ) {
        return LOC_ERR;
    }
    
    CloseHandle(Archivo);
    return Ret;
}

void Enter(void) {
    EVENTO_TECLA tecla = {0};
    Imprimir("[Enter]", NULL);
    CapturarTeclaUTF8(&tecla);
}

U8 ProcesoEXE(
    char *dir_exe,
    char *comando
) {
    Byte_t retorno = 0;
   
    WINBOOL proceso_exe;
    DEBUG_EVENT __EVENTOS__ = {0};

    PROCESS_INFORMATION datos_del_proceso = {0};
    STARTUPINFOA info = {0};
    info.cb = sizeof(info);
   
    proceso_exe = CreateProcessA(
        dir_exe,
        comando,
        NULL,
        NULL,
        FALSE,
        (DEBUG_ONLY_THIS_PROCESS),
        NULL,
        NULL,
        &info,
        &datos_del_proceso
    );

    
}


void ImprimirExcepcion(
    DWORD __EXCEPCION__
) {
    switch (__EXCEPCION__)
    {
    case EXCEPTION_ACCESS_VIOLATION:
        Imprimir("EXCEPTION_ACCESS_VIOLATION (Violacion por acceso invalido en memoria)", NULL);
        break;

    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
        Imprimir("EXCEPTION_ARRAY_BOUNDS_EXCEEDED (Acceso fuera de los limites de un array)", NULL);
        break;

    case EXCEPTION_BREAKPOINT:
        Imprimir("EXCEPTION_BREAKPOINT (Punto de interrupcion)", NULL);
        break;

    case EXCEPTION_DATATYPE_MISALIGNMENT:
        Imprimir("EXCEPTION_DATATYPE_MISALIGNMENT (Acceso desalineado a datos)", NULL);
        break;

    case EXCEPTION_FLT_DENORMAL_OPERAND:
        Imprimir("EXCEPTION_FLT_DENORMAL_OPERAND (Operando denormalizado en una operacion de punto flotante)", NULL);
        break;

    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
        Imprimir("EXCEPTION_FLT_DIVIDE_BY_ZERO (Division de punto flotante por cero)", NULL);
        break;

    case EXCEPTION_FLT_INEXACT_RESULT:
        Imprimir("EXCEPTION_FLT_INEXACT_RESULT (Resultado inexacto de punto flotante)", NULL);
        break;

    case EXCEPTION_FLT_INVALID_OPERATION:
        Imprimir("EXCEPTION_FLT_INVALID_OPERATION (Operacion invalida de punto flotante)", NULL);
        break;

    case EXCEPTION_FLT_OVERFLOW:
        Imprimir("EXCEPTION_FLT_OVERFLOW (Desbordamiento de punto flotante)", NULL);
        break;

    case EXCEPTION_FLT_STACK_CHECK:
        Imprimir("EXCEPTION_FLT_STACK_CHECK (Desbordamiento o corrupcion de la pila de punto flotante)", NULL);
        break;

    case EXCEPTION_FLT_UNDERFLOW:
        Imprimir("EXCEPTION_FLT_UNDERFLOW (Subdesbordamiento de punto flotante)", NULL);
        break;

    case EXCEPTION_ILLEGAL_INSTRUCTION:
        Imprimir("EXCEPTION_ILLEGAL_INSTRUCTION (Instruccion ilegal)", NULL);
        break;

    case EXCEPTION_IN_PAGE_ERROR:
        Imprimir("EXCEPTION_IN_PAGE_ERROR (Error al cargar una pagina de memoria)", NULL);
        break;

    case EXCEPTION_INT_DIVIDE_BY_ZERO:
        Imprimir("EXCEPTION_INT_DIVIDE_BY_ZERO (Division entera por cero)", NULL);
        break;

    case EXCEPTION_INT_OVERFLOW:
        Imprimir("EXCEPTION_INT_OVERFLOW (Desbordamiento de una operacion entera)", NULL);
        break;

    case EXCEPTION_INVALID_DISPOSITION:
        Imprimir("EXCEPTION_INVALID_DISPOSITION (Disposicion de excepcion invalida)", NULL);
        break;

    case EXCEPTION_NONCONTINUABLE_EXCEPTION:
        Imprimir("EXCEPTION_NONCONTINUABLE_EXCEPTION (Excepcion no continuable)", NULL);
        break;

    case EXCEPTION_PRIV_INSTRUCTION:
        Imprimir("EXCEPTION_PRIV_INSTRUCTION (Instruccion privilegiada)", NULL);
        break;

    case EXCEPTION_SINGLE_STEP:
        Imprimir("EXCEPTION_SINGLE_STEP (Ejecucion paso a paso)", NULL);
        break;

    case EXCEPTION_STACK_OVERFLOW:
        Imprimir("EXCEPTION_STACK_OVERFLOW (Desbordamiento de la pila)", NULL);
        break;
    
    case DBG_CONTROL_C:
        Imprimir("DBG_CONTROL_C (se precionó Ctrl + C durante su ejecución)", NULL);
        break;

    default:
        Imprimir("Excepcion desconocida", NULL);
        break;
    }
}
