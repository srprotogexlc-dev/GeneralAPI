#include "FuncGeneral.h"
#include <math.h>

U16 LeerBit(
    Byte_t BYTE,
    U8 BIT_DE_0_A_7
) {
    if (BIT_DE_0_A_7 > 7) return LeerBit_Error_Indice_De_Bit_Invalido;

    if (BYTE & (0x01<<BIT_DE_0_A_7))
        return INFO_LeerBit__1;
    return INFO_LeerBit__0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t EscribirBit(
    Byte_t *BYTE,
    U8 BIT_DE_0_A_7,
    Bool_t ESTADO_DE_BIT_EN_1
) {
    if (BYTE == NULL) return EscribirBit_Error_Puntero_A_Byte_NULL;
    if (BIT_DE_0_A_7 > 7) return EscribirBit_Error_Indice_De_Bit_Invalido;

    if (ESTADO_DE_BIT_EN_1 == Si)
        *BYTE |= (0x01<<BIT_DE_0_A_7);
    else
        *BYTE &= ~(0x01<<BIT_DE_0_A_7);

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t SacarDirectorioActual(
    const char  *UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada,
    char  *UBICACION_MODIFICADA_resultado,
    size_t LONGITUD_DEL_BUFFER_DE_RESULTADO,
    Bool_t DEJAR_BARRA_INVERTIDA
) {
    if (
        UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada   == NULL ||
        UBICACION_MODIFICADA_resultado             == NULL
    )
        return SacarDirectorioActual_Error_Punteros_NULLs;

    if (DEJAR_BARRA_INVERTIDA == 0)
        DEJAR_BARRA_INVERTIDA = No;
    size_t i_r = 0;

    {
        size_t i_e = 0;

        while (UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada[i_e] != 0x00)
            i_e++;

        if (i_e >= LONGITUD_DEL_BUFFER_DE_RESULTADO)
            return SacarDirectorioActual_Error_Longitud_Corta;

        while (UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada[i_r] != 0x00) {
            UBICACION_MODIFICADA_resultado[i_r] = UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada[i_r];
            i_r++;
        }
        UBICACION_MODIFICADA_resultado[i_r] = 0x00;
    }

    while (i_r != 0) {
        if (
            UBICACION_MODIFICADA_resultado[i_r] == '\\' ||
            UBICACION_MODIFICADA_resultado[i_r] == '/'
        ) {
            if (DEJAR_BARRA_INVERTIDA == No)
                UBICACION_MODIFICADA_resultado[i_r] = 0x00;

            break;
        } else {
            UBICACION_MODIFICADA_resultado[i_r] = 0x00;
        }
        i_r--;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t LimpiarBuffer(
    Byte_t *BUFFER,
    size_t  LONGITUD_DE_BUFFER
) {
    if (BUFFER == NULL)
        return LimpiarBuffer_Error_Puntero_NULL;

    size_t i = 0;
    while (i < LONGITUD_DE_BUFFER) {
        BUFFER[i] = 0x00;
        i++;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t TipoReprDeSignos() {
    signed char _referencia_ = -5;
    Byte_t* interno = (Byte_t*)&_referencia_;

    if ((Byte_t)(*interno) == 0b10000101)
        return _SIGNO_Y_MAGNITUD_;
    else if ((Byte_t)(*interno) == 0b11111010)
        return _COMPLEMENTO_UNO_;
    else
        return _COMPLEMENTO_DOS_;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t CopiarBuffers(
    void   *BUFFER_ORIGEN,
    void   *BUFFER_DESTINO,
    size_t  LONGITUD_DEL_BUFFER_ORIGEN,
    size_t  LONGITUD_DEL_BUFFER_DESTINO,
    Bool_t  COMPROBAR_SOLAPAMIENTO_DE_BUFFERS
) {
    if (
        BUFFER_DESTINO == NULL ||
        BUFFER_ORIGEN  == NULL
    ) return CopiarBuffers_Error_Punteros_Buffers_NULLs;
    

    if (
        LONGITUD_DEL_BUFFER_DESTINO == 0 ||
        LONGITUD_DEL_BUFFER_ORIGEN  == 0
    ) return CopiarBuffers_Error_Longitudes_Buffers_Cero;
     
    if (COMPROBAR_SOLAPAMIENTO_DE_BUFFERS == Si) {
        if (BUFFER_DESTINO != BUFFER_ORIGEN) {
            UPTR Origen  = (UPTR)BUFFER_ORIGEN;
            UPTR Destino = (UPTR)BUFFER_DESTINO;
            if (Origen > Destino) {
                if ((Destino + LONGITUD_DEL_BUFFER_DESTINO) > Origen)
                    return CopiarBuffers_Error_Solapamiento_Buffers_Destino_Origen;
            }
            else {
                if ((Origen + LONGITUD_DEL_BUFFER_ORIGEN) > Destino)
                    return CopiarBuffers_Error_Solapamiento_Buffers_Origen_Destino;
            }
        } else {
            return CopiarBuffers_Error_Mismos_Punteros_Origen_Destino;
        }
    }
    
    size_t i = 0;

    while (
        i < LONGITUD_DEL_BUFFER_DESTINO &&
        i < LONGITUD_DEL_BUFFER_ORIGEN
    ) {
        *(((Byte_t*)BUFFER_DESTINO) + i) = *(((Byte_t*)BUFFER_ORIGEN) + i);
        i++;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t ComprobarListaDeTexto(
    COMPROBACION_PARAMs *PARAMETROS
) {
    #define dParams (*PARAMETROS)
    if (PARAMETROS == NULL)
        return ComprobarListaDeTexto_Error_Estructura_NULL;
    
    if (dParams.Campo_datos_de_entrada._LISTA_DE_TEXTO_C_ == NULL)
        return ComprobarListaDeTexto_Error_Puntero_De_Lista_De_Texto_C_NULL;
    
    if (dParams.Campo_datos_de_entrada._LONGITUD_DE_LA_LISTA_ == 0)
        return ComprobarListaDeTexto_Error_Longitud_Cero;
    

    const char* lista_de_texto_c    = dParams.Campo_datos_de_entrada._LISTA_DE_TEXTO_C_;
    size_t  longitud_de_datos_ent   = dParams.Campo_datos_de_entrada._LONGITUD_DE_LA_LISTA_;
    size_t* lista_de_sizes          = NULL;
    size_t  cantidad_de_sizes       = 0;
    Bool_t  Guardar_cantidad        = No;

    if (dParams._GUARDAR_POSICIONES_DE_INICIO_DE_CADENAS_ == Si) {
        if (dParams.Campo_datos_de_salida._LISTA_DE_SIZEs__GUARDADO_DE_INDICES_ == NULL)
            Guardar_cantidad = No;
        else
            Guardar_cantidad = Si;
    }

    if (Guardar_cantidad) {
        if (dParams.Campo_datos_de_salida._CANTIDAD_DE_SIZEs_ == 0)
            return ComprobarListaDeTexto_Error_Cantidad_De_Sizes_Cero;
    }

    if (Guardar_cantidad) {
        lista_de_sizes     = dParams.Campo_datos_de_salida._LISTA_DE_SIZEs__GUARDADO_DE_INDICES_;
        cantidad_de_sizes  = dParams.Campo_datos_de_salida._CANTIDAD_DE_SIZEs_;
    }

    enum PASOS {
        NADA,
        TEXTO_C,
        CARACTER_CERO,
        TERMINO
    };

    Byte_t ETAPAS = NADA;
    Byte_t CARACTER = 0;
    size_t i = 0;
    size_t sizes_i = 0;

    while (i < longitud_de_datos_ent) {
        CARACTER = (Byte_t)(lista_de_texto_c[i]);

        if (ETAPAS == NADA) {
            if (CARACTER == '\0')
                return ComprobarListaDeTexto_Error_Inicio_Con_Cero;
            ETAPAS = TEXTO_C;
            if (Guardar_cantidad) {
                if (sizes_i >= cantidad_de_sizes)
                    return ComprobarListaDeTexto_Error_Lista_Sizes_Insuficientes;
                lista_de_sizes[sizes_i] = i;
                sizes_i += 1;
            }
            continue;
        } else if (ETAPAS == TEXTO_C) {
            if (CARACTER == '\0')
                ETAPAS = CARACTER_CERO;

        } else if (ETAPAS == CARACTER_CERO) {
            if (CARACTER == '\0') {
                ETAPAS = TERMINO;
                break;
            }
            ETAPAS = TEXTO_C;
            if (Guardar_cantidad) {
                if (sizes_i >= cantidad_de_sizes)
                    return ComprobarListaDeTexto_Error_Lista_Sizes_Insuficientes;
                lista_de_sizes[sizes_i] = i;
                sizes_i += 1;
            }
            continue;
        }

        i++;
    }
    if (ETAPAS == NADA)
        return ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP1;
    else if (ETAPAS == TEXTO_C)
        return ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP2;
    else if (ETAPAS == CARACTER_CERO)
        return ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP3;

    return 0;
    #undef dParams
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


U16 CompararBuffers(
    const void   *BUFFER_A,
    const void   *BUFFER_B,
    size_t  LONGITUD_DEL_BUFFER_A,
    size_t  LONGITUD_DEL_BUFFER_B,
    Bool_t  LA_LONGITUD_DETERMINA_EL_RESULTADO
) {

    if (BUFFER_A == NULL || BUFFER_B == NULL) return CompararBuffers_Error_Punteros_Buffers_NULL;
    if (
        LONGITUD_DEL_BUFFER_A == 0 ||
        LONGITUD_DEL_BUFFER_B == 0
    ) return CompararBuffers_Error_Longitudes_Ceros;
    Bool_t Diferencia = No;
    size_t i = 0;

    if (LA_LONGITUD_DETERMINA_EL_RESULTADO == Si) {
        if (LONGITUD_DEL_BUFFER_A != LONGITUD_DEL_BUFFER_B)
            return INFO_CompararBuffers__SiDiferencia2;
    }

    while (i < LONGITUD_DEL_BUFFER_A && i < LONGITUD_DEL_BUFFER_B) {
        if (((U8*)BUFFER_A)[i] != ((U8*)BUFFER_B)[i]) {
            Diferencia = Si;
            break;
        }
        i++;
    }
 
    if (Diferencia)
        return INFO_CompararBuffers__SiDiferencia1;
    
    return INFO_CompararBuffers__NoDiferencia;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t InvertirBuffer(
    Byte_t *BUFFER,
    size_t LONGITUD_DE_BUFFER,
    U8 UNIDAD_DE_BYTE_HACIA_BIT
) {
    if (BUFFER == NULL) return InvertirBuffer_Error_Puntero_Buffer_NULL;
    if (LONGITUD_DE_BUFFER == 0) return InvertirBuffer_Error_Longitud_Cero;
    switch (UNIDAD_DE_BYTE_HACIA_BIT) {
        case UNIDAD_DE_BYTE:  case UNIDAD_DE_NIBBLE:
        case UNIDAD_DE_DIBIT: case UNIDAD_DE_BIT:
        break;
        default: return InvertirBuffer_Error_Parametro_De_Unidad_Invalido;
    }

    if (UNIDAD_DE_BYTE_HACIA_BIT == UNIDAD_DE_BYTE) {
        if (LONGITUD_DE_BUFFER == 1)
            return 0; // no hay nada de qué invertir.
        
        size_t Ubicacion_para_detenerse = LONGITUD_DE_BUFFER / 2;
        size_t PosicionByte = 0;

        while (PosicionByte < Ubicacion_para_detenerse) {
            Byte_t ElemIz = BUFFER[PosicionByte];
            Byte_t ElemDe = BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte];

            BUFFER[PosicionByte] = ElemDe;
            BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte] = ElemIz;

            ++PosicionByte;
        }
    } else if (UNIDAD_DE_BYTE_HACIA_BIT == UNIDAD_DE_NIBBLE) {
        if (LONGITUD_DE_BUFFER == 1) {
            BUFFER[0] = (((BUFFER[0])>>4) & 0x0f) | (((BUFFER[0])<<4) & 0xf0);
            return 0;
        }
        size_t Ubicacion_para_detenerse = LONGITUD_DE_BUFFER / 2;
        size_t PosicionByte = 0;

        while (PosicionByte < Ubicacion_para_detenerse) {
            Byte_t ElemIz = BUFFER[PosicionByte];
            Byte_t ElemDe = BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte];

            ElemIz = ((ElemIz>>4)&0x0f) | ((ElemIz<<4)&0xf0);
            ElemDe = ((ElemDe>>4)&0x0f) | ((ElemDe<<4)&0xf0);

            BUFFER[PosicionByte] = ElemDe;
            BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte] = ElemIz;

            ++PosicionByte;
        }

        if ((LONGITUD_DE_BUFFER % 2) != 0) {
            BUFFER[PosicionByte] = (((BUFFER[PosicionByte])>>4) & 0x0f) | (((BUFFER[PosicionByte])<<4) & 0xf0);
        }
    } else if (UNIDAD_DE_BYTE_HACIA_BIT == UNIDAD_DE_DIBIT) {
        if (LONGITUD_DE_BUFFER == 1) {
            // 0b0101 1100
            BUFFER[0] = (((BUFFER[0])<<6)&0xc0) | (((BUFFER[0])<<2)&0x30) | (((BUFFER[0])>>6)&0x03) | (((BUFFER[0])>>2)&0x0c);
            return 0;
        }

        size_t Ubicacion_para_detenerse = LONGITUD_DE_BUFFER / 2;
        size_t PosicionByte = 0;

        while (PosicionByte < Ubicacion_para_detenerse) {
            Byte_t ElemIz = BUFFER[PosicionByte];
            Byte_t ElemDe = BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte];
            // 00011011|00011011 -> 11100100|11100100
            ElemIz = ((ElemIz<<6)&0xc0) | ((ElemIz<<2)&0x30) | ((ElemIz>>6)&0x03) | ((ElemIz>>2)&0x0c);
            ElemDe = ((ElemDe<<6)&0xc0) | ((ElemDe<<2)&0x30) | ((ElemDe>>6)&0x03) | ((ElemDe>>2)&0x0c);

            BUFFER[PosicionByte] = ElemDe;
            BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte] = ElemIz;

            ++PosicionByte;
        }

        if ((LONGITUD_DE_BUFFER % 2) != 0) {
            BUFFER[PosicionByte] = (((BUFFER[PosicionByte])<<6)&0xc0) | (((BUFFER[PosicionByte])<<2)&0x30) | (((BUFFER[PosicionByte])>>6)&0x03) | (((BUFFER[PosicionByte])>>2)&0x0c);
        }
    } else {
        if (LONGITUD_DE_BUFFER == 1) {
            U8 PosicionBit = 0;
            Byte_t Copia = BUFFER[0];
            for (; PosicionBit < 8; PosicionBit++) {
                U16 R = LeerBit(Copia, PosicionBit);
                if (NublarError16(R) == INFO_LeerBit__1) {
                    EscribirBit(&(BUFFER[0]), (7-PosicionBit), 1);
                } else {
                    EscribirBit(&(BUFFER[0]), (7-PosicionBit), 0);
                }
            }
            return 0;
        }

        size_t Ubicacion_para_detenerse = LONGITUD_DE_BUFFER / 2;
        size_t PosicionByte = 0;

        while (PosicionByte < Ubicacion_para_detenerse) {
            Byte_t ElemIz = BUFFER[PosicionByte];
            Byte_t ElemDe = BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte];

            U8 PosicionBit = 0;
            Byte_t Copia = ElemIz;
            for (; PosicionBit < 8; PosicionBit++) {
                U16 R = LeerBit(Copia, PosicionBit);
                if (NublarError16(R) == INFO_LeerBit__1) {
                    EscribirBit(&(ElemIz), (7-PosicionBit), 1);
                } else {
                    EscribirBit(&(ElemIz), (7-PosicionBit), 0);
                }
            }
            PosicionBit = 0;
            Copia = ElemDe;
            for (; PosicionBit < 8; PosicionBit++) {
                U16 R = LeerBit(Copia, PosicionBit);
                if (NublarError16(R) == INFO_LeerBit__1) {
                    EscribirBit(&(ElemDe), (7-PosicionBit), 1);
                } else {
                    EscribirBit(&(ElemDe), (7-PosicionBit), 0);
                }
            }

            BUFFER[PosicionByte] = ElemDe;
            BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte] = ElemIz;

            ++PosicionByte;
        }

        if ((LONGITUD_DE_BUFFER % 2) != 0) {
            U8 PosicionBit = 0;
            Byte_t Copia = BUFFER[PosicionByte];
            for (; PosicionBit < 8; PosicionBit++) {
                U16 R = LeerBit(Copia, PosicionBit);
                if (NublarError16(R) == INFO_LeerBit__1) {
                    EscribirBit(&(BUFFER[PosicionByte]), (7-PosicionBit), 1);
                } else {
                    EscribirBit(&(BUFFER[PosicionByte]), (7-PosicionBit), 0);
                }
            }
        }
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/

// TODO: continuar...

U16 BuscarEnBuffer(
    const void *BUFFER,
    const void *ELEMENTO,
    size_t LONGITUD_DEL_BUFFER,
    size_t LONGITUD_DEL_ELEMENTO,
    size_t POSICION_DE_BUSQUEDA_O_CERO,
    size_t *UBICACION_RESULTANTE_EN_BYTE
) {
    if (BUFFER == NULL || ELEMENTO == NULL) 
        return BuscarEnBuffer_Error_Puntero_Buffer_O_Elemento_NULL;
    if (LONGITUD_DEL_BUFFER == 0 || LONGITUD_DEL_ELEMENTO == 0) 
        return BuscarEnBuffer_Error_Longitud_Buffer_O_Elemento_Cero;
    if (POSICION_DE_BUSQUEDA_O_CERO > LONGITUD_DEL_BUFFER)
        return BuscarEnBuffer_Error_Posicion_De_Busqueda_Mayor_A_Longitud_Buffer;
    if (LONGITUD_DEL_ELEMENTO >= LONGITUD_DEL_BUFFER)
        return BuscarEnBuffer_Error_Longitud_Elemento_Mayor_A_Longitud_Buffer;
    if (POSICION_DE_BUSQUEDA_O_CERO > (LONGITUD_DEL_BUFFER - LONGITUD_DEL_ELEMENTO))
        return BuscarEnBuffer_Error_Posicion_De_Busqueda_Fuera_De_Los_Limites;

        
    size_t UbByte = POSICION_DE_BUSQUEDA_O_CERO;

    //          0x11    0x22    0x33    0x44    0x55    0x66 == 6 byte
    //          i=0     i=1     i=2     i=3     i=4     i=5
    // limiteUb:                                ^^^^
    // 0x1122 == 2 byte
    // Limite = 6-2 = 4 

    const Byte_t *BufferB = BUFFER;
    const Byte_t *ElementoB = ELEMENTO;
    Bool_t Iguales = No;

    while (UbByte <= LONGITUD_DEL_BUFFER-LONGITUD_DEL_ELEMENTO) {
        if (BufferB[UbByte] == ElementoB[0]) {
            size_t i_Elem = 0;
            while (i_Elem < LONGITUD_DEL_ELEMENTO) {
                if (BufferB[UbByte+i_Elem] == ElementoB[i_Elem]) {
                    Iguales = Si;
                } else {
                    Iguales = No;
                    break;
                }
                ++i_Elem;
            }
        } else {
            Iguales = No;
        }

        if (Iguales) break;
        ++UbByte;
    }

    if (!Iguales) {
        return INFO_BuscarEnBuffer__Elemento_No_Encontrado;
    }

    if (UBICACION_RESULTANTE_EN_BYTE != NULL)
        *UBICACION_RESULTANTE_EN_BYTE = UbByte;

    return INFO_BuscarEnBuffer__Elemento_Encontrado;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t DesplazarBuffer(
    Byte_t *BUFFER,
    size_t LONGITUD_DE_BUFFER,
    size_t CANTIDAD_DE_DESPLAZAMIENTO,
    Bool_t HACIA_LA_IZQUIERDA,
    Bool_t A_UNIDAD_DE_BYTE,
    Bool_t DESPLAZAMIENTO_CIRCULAR
) {
    if (BUFFER == NULL)
        return DesplazarBuffer_Error_Puntero_Buffer_NULL;
    if (LONGITUD_DE_BUFFER == 0)
        return DesplazarBuffer_Error_Longitud_Es_Cero;
    if (CANTIDAD_DE_DESPLAZAMIENTO == 0)
        return 0;
    
    if (A_UNIDAD_DE_BYTE == Si) {
        if (CANTIDAD_DE_DESPLAZAMIENTO >= LONGITUD_DE_BUFFER) {
            if (DESPLAZAMIENTO_CIRCULAR == No) {
                LimpiarBuffer(BUFFER, LONGITUD_DE_BUFFER);
                // Pruebas de que pueden haber contratos justos en C (XD):
                // |   Byte_t LimpiarBuffer(Byte_t *BUFFER, size_t LONGITUD_DE_BUFFER)
                return 0;
            }
        }
        size_t i = 0;    // es para la cantidad de desplazamiento

        // 0x12 34 56 78 -circular-> 0x78 12 34 56
        if (DESPLAZAMIENTO_CIRCULAR == Si) {
            if (LONGITUD_DE_BUFFER == 1)
                return 0; // no tiene sentido hacer la operación con una longitud de 1.
            
            while (i < CANTIDAD_DE_DESPLAZAMIENTO) {

                if (HACIA_LA_IZQUIERDA == Si) {
                    size_t des = LONGITUD_DE_BUFFER - 1;
                    Byte_t actual = BUFFER[des];
                    Byte_t adelante = 0;

                    while (des > 0) {
                        adelante = BUFFER[des - 1];

                        BUFFER[des - 1] = actual;
                        actual = adelante;

                        --des;
                    }

                    BUFFER[LONGITUD_DE_BUFFER - 1] = actual;
                } else {
                    size_t des = 0; // indice del buffer para desreferencia
                    Byte_t actual = 0;
                    Byte_t adelante = 0;
                    actual = BUFFER[des];

                    while (des < LONGITUD_DE_BUFFER) {
                        if (des >= (LONGITUD_DE_BUFFER-1)) {
                            adelante = BUFFER[des-(LONGITUD_DE_BUFFER-1)];
                        } else {
                            adelante = BUFFER[des+1];
                        }

                        if (des >= (LONGITUD_DE_BUFFER-1)) {
                            BUFFER[des-(LONGITUD_DE_BUFFER-1)] = actual;
                        } else {
                            BUFFER[des+1] = actual;
                        }
                        actual = adelante;

                        ++des;
                    }
                }
                
                ++i;
            }
        } else {
            if (LONGITUD_DE_BUFFER == 1) {
                *BUFFER = 0;
                return 0;
            }

            while (i < CANTIDAD_DE_DESPLAZAMIENTO) {
                
                if (HACIA_LA_IZQUIERDA == Si) {
                    size_t des = LONGITUD_DE_BUFFER-1;
                    Byte_t tmp1 = 0;
                    Byte_t tmp2 = 0;
                    Bool_t hay_ceros = Si;

                    while (des > 0) {
                        if (BUFFER[des] == 0x00 && hay_ceros) {
                            --des;
                        } else {
                            if (hay_ceros) {
                                tmp1 = BUFFER[des];
                                tmp2 = BUFFER[des-1];

                                BUFFER[des] = 0x00;
                                BUFFER[des-1] = tmp1;
                            } else {
                                tmp1 = BUFFER[des-1];
                                BUFFER[des-1] = tmp2;
                                tmp2 = tmp1;
                            }

                            hay_ceros = No;

                            --des;
                        }

                        if (des == 0) {
                            if (hay_ceros)
                                BUFFER[0] = 0;
                            break;
                        }
                    }

                    if (hay_ceros) {
                        return 0;
                        // ya no hace falta hacer más desplazamiento no circular.
                    }

                } else {
                    size_t des = 0;
                    Byte_t tmp1 = 0;
                    Byte_t tmp2 = 0;
                    Bool_t hay_ceros = Si;

                    while (des < LONGITUD_DE_BUFFER) {
                        if (BUFFER[des] == 0x00 && hay_ceros) {
                            ++des;
                        } else {
                            if (hay_ceros) {
                                tmp1 = BUFFER[des];
                                tmp2 = BUFFER[des+1];

                                BUFFER[des] = 0x00;
                                BUFFER[des+1] = tmp1;
                            } else {
                                tmp1 = BUFFER[des+1];
                                BUFFER[des+1] = tmp2;
                                tmp2 = tmp1;
                            }
                            hay_ceros = No;

                            ++des;
                        }

                        if (des >= (LONGITUD_DE_BUFFER - 1)) {
                            if (hay_ceros)
                                BUFFER[des] = 0;
                            break;
                        }
                    }

                    if (hay_ceros) {
                        return 0;
                        // ya no hace falta hacer más desplazamiento no circular.
                    }
                }
                ++i;
            }
        }

        
    } else {
        if ((CANTIDAD_DE_DESPLAZAMIENTO / 8) >= LONGITUD_DE_BUFFER) {
            if (DESPLAZAMIENTO_CIRCULAR == No) {
                LimpiarBuffer(BUFFER, LONGITUD_DE_BUFFER);
                return 0;
            }
        }
        
        while (CANTIDAD_DE_DESPLAZAMIENTO > 0) {
            // 10010010 | 01100010 --?-> 01001001 | 00110001
            /* metodo ideado?????
                1) 10010010 leer el último bit del primer byte
                |         ^
                2) 10010010 >> 1 desplazarlo
                |
                3) 01100010 leer su último bit con el siguiente byte.
                |         ^
                3) 01100010 >> 1 desplazar el segundo byte
                |
                4) 0<<7 | 00110001 escribir el bit del byte anterior al siguiente.
            /---|
            |   5) ir con el siguiente byte y repetir.
            |
            |
            \---excepción) si termina, escribimos el bit leido en el último
                |          byte de la iteración al primer byte.

            */

            U8 UltimoBit1 = 0;
            U8 UltimoBit2 = 0;
            size_t i = 0;
            Bool_t Cambiar = Si;

            if (HACIA_LA_IZQUIERDA == Si) {
                i = LONGITUD_DE_BUFFER-1;
                //      10001001 | 00010000 | 01001001
                // r =  00010010 | 00100000 | 10010011
                
                //      00010010 | 00100000 | 10010010
                // long = 3
                // u1 = 1
                // u2 = 2
                // i = 0
                // cam = no
                while (i >= 0) {
                    if (Cambiar) {
                        if (NublarError16(LeerBit(BUFFER[i], 7)) == INFO_LeerBit__0) {
                            UltimoBit1 = 2; // significa 0
                        } else {
                            UltimoBit1 = 1; // significa 1
                        }
                        if (UltimoBit2 != 0 && UltimoBit2 != 2) {
                            BUFFER[i] = (BUFFER[i]<<1)|0x01;
                        } else {
                            BUFFER[i] = (BUFFER[i]<<1);
                        }
                        Cambiar = No;
                    } else {
                        if (NublarError16(LeerBit(BUFFER[i], 7)) == INFO_LeerBit__0) {
                            UltimoBit2 = 2; // significa 0
                        } else {
                            UltimoBit2 = 1; // significa 1
                        }
                        if (UltimoBit1 == 2) {
                            BUFFER[i] = (BUFFER[i]<<1);
                        } else {
                            BUFFER[i] = (BUFFER[i]<<1)|0x01;
                        }
                        Cambiar = Si;
                    }
                
                    if (i == 0) {break;}
                    --i;
                }
                if (DESPLAZAMIENTO_CIRCULAR == Si) {
                    if (Cambiar == Si) {
                        if (UltimoBit2 == 1) {
                            BUFFER[LONGITUD_DE_BUFFER-1] |= 0x01; 
                        }
                    } else {
                        if (UltimoBit1 == 1) {
                            BUFFER[LONGITUD_DE_BUFFER-1] |= 0x01; 
                        }
                    }
                }
            } else {

                while (i < LONGITUD_DE_BUFFER) {

                    if (Cambiar) {
                        if (NublarError16(LeerBit(BUFFER[i], 0)) == INFO_LeerBit__0) {
                            UltimoBit1 = 2; // significa 0
                        } else {
                            UltimoBit1 = 1; // significa 1
                        }
                        if (UltimoBit2 != 0 && UltimoBit2 != 2) {
                            BUFFER[i] = (BUFFER[i]>>1)|0x80;
                        } else {
                            BUFFER[i] = (BUFFER[i]>>1);
                        }
                        Cambiar = No;
                    } else {
                        if (NublarError16(LeerBit(BUFFER[i], 0)) == INFO_LeerBit__0) {
                            UltimoBit2 = 2; // significa 0
                        } else {
                            UltimoBit2 = 1; // significa 1
                        }
                        if (UltimoBit1 == 2) {
                            BUFFER[i] = (BUFFER[i]>>1);
                        } else {
                            BUFFER[i] = (BUFFER[i]>>1)|0x80;
                        }
                        Cambiar = Si;
                    }
                
                    ++i;
                }
                if (DESPLAZAMIENTO_CIRCULAR == Si) {
                    if (Cambiar == Si) {
                        if (UltimoBit2 == 1) {
                            BUFFER[0] |= 0x80;
                        }
                    } else {
                        if (UltimoBit1 == 1) {
                            BUFFER[0] |= 0x80;
                        }
                    }
                }
            }
            --CANTIDAD_DE_DESPLAZAMIENTO;
        }
    }
    
    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t ConcatenarBuffers(
    void *BUFFER_PRINCIPAL,
    const void *BUFFER_CONCATENAR,
    size_t LONGITUD_DEL_BUFFER_PRINCIPAL,
    size_t LONGITUD_DEL_BUFFER_CONCATENAR,
    size_t INDICE_DE_CONCATENACION,
    Bool_t FORZAR_CONCATENACION
) {
    if (
        BUFFER_PRINCIPAL == NULL ||
        BUFFER_CONCATENAR == NULL
    ) {return ConcatenarBuffers_Error_Puntero_Principal_O_Concatenar_NULL;}
    if (
        LONGITUD_DEL_BUFFER_CONCATENAR == 0 || 
        LONGITUD_DEL_BUFFER_PRINCIPAL == 0
    ) {
        return ConcatenarBuffers_Error_Longitud_Principal_O_Concatenar_Cero;
    }
    if (INDICE_DE_CONCATENACION == 0) {
        return ConcatenarBuffers_Error_Indice_De_Concatenacion_Cero;
    }
    if (INDICE_DE_CONCATENACION >= LONGITUD_DEL_BUFFER_PRINCIPAL) {
        return CompararBuffers_Error_Ubicacion_Igual_O_Mayor_A_Longitud_Principal;
    }
    if (
        (
            (LONGITUD_DEL_BUFFER_PRINCIPAL-INDICE_DE_CONCATENACION) 
            > 
            LONGITUD_DEL_BUFFER_CONCATENAR
        )
        &&
        FORZAR_CONCATENACION == No
    ) {
        return ConcatenarBuffers_Error_Espacio_Insuficiente;
    }

    size_t i = 0;
    while (
        ((i+INDICE_DE_CONCATENACION) < LONGITUD_DEL_BUFFER_PRINCIPAL) &&
        i < LONGITUD_DEL_BUFFER_CONCATENAR
    ) {
        ((Byte_t*)BUFFER_PRINCIPAL)[i+INDICE_DE_CONCATENACION] = ((const Byte_t*)BUFFER_CONCATENAR)[i];
        ++i;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t LlenarBuffer(
    void *BUFFER,
    const void *PUNTERO__ELEMENTO,
    size_t  LONGITUD_DEL_BUFFER,
    size_t  LONGITUD_DEL_ELEMENTO,
    Bool_t  FORZAR_LLENADO
) {
    if (BUFFER == NULL || PUNTERO__ELEMENTO == NULL) {
        return LlenarBuffer_Error_Puntero_Buffer_O_Elemento_NULL;
    }
    if (
        LONGITUD_DEL_BUFFER == 0 ||
        LONGITUD_DEL_ELEMENTO == 0
    ) {
        return LlenarBuffer_Error_Longitud_Buffer_O_Elemento_Cero;
    }
    if (FORZAR_LLENADO == No) {
        if((LONGITUD_DEL_BUFFER%LONGITUD_DEL_ELEMENTO) != 0) {
            return LlenarBuffer_Error_Operacion_Invalida;
        }
    }
    size_t i = 0;
    while (i < LONGITUD_DEL_BUFFER) {
        if (LONGITUD_DEL_ELEMENTO == 1) {
            ((Byte_t*)BUFFER)[i] = *((Byte_t*)PUNTERO__ELEMENTO);
        } else {
            size_t i2 = 0;
            while (
                i2 < LONGITUD_DEL_ELEMENTO &&
                (i+i2) < LONGITUD_DEL_BUFFER
            ) {
                ((Byte_t*)BUFFER)[i+i2] = ((Byte_t*)PUNTERO__ELEMENTO)[i2];
                ++i2; 
            }
        }
        LONGITUD_DEL_BUFFER += LONGITUD_DEL_ELEMENTO;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t IntercambiarBuffers(
    void *BUFFER_A,
    void *BUFFER_B,
    size_t LONGITUD_DEL_BUFFER_A,
    size_t LONGITUD_DEL_BUFFER_B
    // no permite representacion: representacion regida a Byte_t
) {
    if (
        BUFFER_A == NULL ||
        BUFFER_B == NULL
    ) {
        return IntercambiarBuffers_Error_BufA_O_BufB_NULL;
    }
    if (
        LONGITUD_DEL_BUFFER_A == 0 ||
        LONGITUD_DEL_BUFFER_B == 0
    ) {
        return IntercambiarBuffers_Error_LongA_O_LongB_Cero;
    }
    if (
        LONGITUD_DEL_BUFFER_A != LONGITUD_DEL_BUFFER_B
    ) {
        return IntercambiarBuffers_Error_LongAB_No_Iguales;
    }

    size_t i = 0;
    while (i < LONGITUD_DEL_BUFFER_A) {
        Byte_t tmp = ((Byte_t*)BUFFER_A)[i];
        ((Byte_t*)BUFFER_A)[i] = ((Byte_t*)BUFFER_B)[i];
        ((Byte_t*)BUFFER_B)[i] = tmp;
        ++i;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t TextoNumeroConversion(
    TIPONUM_PARAMs NUMERO, // estructura con U32, S32 y float
    char TEXTO_C[20],
    U8 BANDERA_OP
) {
    if (TEXTO_C == NULL) {
        return TextoNumeroConversion_Error_Puntero_Texto_NULL;
    }

    if (BANDERA_OP == BANDERA_OP__U32) {
        if (NUMERO.u32 < 10) {
            switch (NUMERO.u32) {
                case 0: TEXTO_C[0] = '0'; break;
                case 1: TEXTO_C[0] = '1'; break;
                case 2: TEXTO_C[0] = '2'; break;
                case 3: TEXTO_C[0] = '3'; break;
                case 4: TEXTO_C[0] = '4'; break;
                case 5: TEXTO_C[0] = '5'; break;
                case 6: TEXTO_C[0] = '6'; break;
                case 7: TEXTO_C[0] = '7'; break;
                case 8: TEXTO_C[0] = '8'; break;
                case 9: TEXTO_C[0] = '9'; break;
            }
            TEXTO_C[1] = '\0';
        } else {
            char texto[12] = {0};
            size_t i = 11;
            do {
                texto[i] = '0'+((NUMERO.u32)%10);

                NUMERO.u32 /= 10;

                --i;
            } while (NUMERO.u32 != 0);

            size_t i2 = 0;
            ++i;
            while (i < 12) {
                TEXTO_C[i2] = texto[i];
                ++i;
                ++i2;
            }
            TEXTO_C[i2] = '\0';
        }
    } else if (BANDERA_OP == BANDERA_OP__I32) {
        size_t i = 11;
        size_t i2 = 0;
        U32 num = (U32)(NUMERO.i32);
        Bool_t es_negativo = No;
        char texto[12] = {0};

        if (NUMERO.i32 < 0) {
            es_negativo = Si;
            num = 0u - num;
        }

        do {
            texto[i] = '0'+(num%10);

            num /= 10;

            --i;
        } while (num != 0);
        

        if (es_negativo == Si) {
            texto[i] = '-';
        }

        while (i < 12) {
            TEXTO_C[i2] = texto[i];
            ++i;
            ++i2;
        }
        TEXTO_C[i2] = '\0';
    } else if (BANDERA_OP == BANDERA_OP__FLOAT) {
        if (NUMERO.Float == 0.0f) {
            if (signbit(NUMERO.Float)) {
                TEXTO_C[0] = '-';
                TEXTO_C[1] = '0';
                TEXTO_C[2] = '.';
                TEXTO_C[3] = '0';
                TEXTO_C[4] = '\0';
            } else {
                TEXTO_C[0] = '+';
                TEXTO_C[1] = '0';
                TEXTO_C[2] = '.';
                TEXTO_C[3] = '0';
                TEXTO_C[4] = '\0';
            }
        } else if (isinf(NUMERO.Float)) {
            if (NUMERO.Float > 0.0) {
                TEXTO_C[0] = '+';
                TEXTO_C[1] = 'I';
                TEXTO_C[2] = 'N';
                TEXTO_C[3] = 'F';
                TEXTO_C[4] = '\0';
            } else {
                TEXTO_C[0] = '-';
                TEXTO_C[1] = 'I';
                TEXTO_C[2] = 'N';
                TEXTO_C[3] = 'F';
                TEXTO_C[4] = '\0';
            }
        } else if (isnan(NUMERO.Float)) {
            TEXTO_C[0] = 'N';
            TEXTO_C[1] = 'A';
            TEXTO_C[2] = 'N';
            TEXTO_C[3] = '\0';
        } else {
            size_t i = 19;
            Bool_t es_negativo = No;
            char texto[20] = {0};
            if (NUMERO.Float < 0.0) {
                es_negativo = Si;
                NUMERO.Float *= -1.0;
            }
            U32 Ent = 0;
            if ((double)(NUMERO.Float) >= (double)UINT32_MAX) {
                Ent = UINT32_MAX;
            } else {
                Ent = (U32)(NUMERO.Float);
            }
            float Dec = (NUMERO.Float)-((float)Ent);

            do {
                texto[i] = '0'+(Ent%10);

                Ent /= 10;

                --i;
            } while (Ent != 0);

            texto[i] = '.';
            --i;

            do {
                Dec *= 10;

                U32 PEnt = 0;
                if (Dec >= 1.0) {
                    PEnt = (U32)Dec;
                    texto[i] = '0'+PEnt;
                } else {
                    texto[i] = '0';
                }

                Dec -= PEnt;

                --i;
            } while (Dec != 0.0 && i > 2);

            if (es_negativo == Si) {
                texto[i] = '-';
            }
            
            
            size_t i2 = 0;
            while (i < 20) {
                TEXTO_C[i2] = texto[i];
                ++i;
                ++i2;
            }
            TEXTO_C[i2] = '\0';
        }
    } else {
        return TextoNumeroConversion_Error_Parametro_BANDERA_OP_Invalido;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


size_t LongitudDeTexto(
    const char *TEXTO_C
) {
    if (TEXTO_C == NULL) {
        return 0;
    }
    size_t i = 0;
    while (TEXTO_C[i] != '\0') {++i;}
    return i;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t TextoMinusMayusConversion(
    char *TEXTO_C,
    Bool_t CONVERSION_A_MAYUSCULAS
) {
    if (TEXTO_C == NULL) {
        return TextoMinusMayusConversion_Error_Puntero_NULL;
    }
    size_t i = 0;
    if (CONVERSION_A_MAYUSCULAS == No) {
        while (TEXTO_C[i] != '\0') {
            if ((TEXTO_C[i]&0x80) == 0x00) {
                if (TEXTO_C[i] >= 'A' && TEXTO_C[i] <= 'Z') {
                    TEXTO_C[i] += 32;
                }
            } else if (TEXTO_C[i] == 0xC3) {
                if (TEXTO_C[i+1] == '\0') {
                    return TextoMinusMayusConversion_Error_Conversion_Incompleta;
                } else {
                    ++i;
    
                    switch (((U16)(TEXTO_C[i])))
                    {
                        case 0x81:case 0x89:
                        case 0x8D:case 0x93:
                        case 0x9A:case 0x91:
                        TEXTO_C[i] += 32;
                        break;
                    }
                }
            }
        }
    } else {
        while (TEXTO_C[i] != '\0') {
            if ((TEXTO_C[i]&0x80) == 0x00) {
                if (TEXTO_C[i] >= 'a' && TEXTO_C[i] <= 'z') {
                    TEXTO_C[i] -= 32;
                }
            } else if (TEXTO_C[i] == 0xC3) {
                if (TEXTO_C[i+1] == '\0') {
                    return TextoMinusMayusConversion_Error_Conversion_Incompleta;
                } else {
                    ++i;
    
                    switch (((U16)(TEXTO_C[i])))
                    {
                        case (0x81+32):case (0x89+32):
                        case (0x8D+32):case (0x93+32):
                        case (0x9A+32):case (0x91+32):
                        TEXTO_C[i] -= 32;
                        break;
                    }
                }
            }
        }
        ++i;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t ConcatenarTexto(
    char *TEXTO_C_DESTINO,
    const char *TEXTO_C_CONCATENACION,
    size_t LONGITUD_DESTINO_BYTE
) {
    if (
        TEXTO_C_DESTINO == NULL || 
        TEXTO_C_CONCATENACION == NULL
    ) {return ConcatenarTexto_Error_Puntero_Destino_O_Concatenacion_NULL;}

    size_t longConcat = 0;
    size_t ub = 0;
    size_t i = 0;
    while (1) {
        if (TEXTO_C_CONCATENACION[longConcat] != '\0') {
            ++longConcat;
        }
        if (TEXTO_C_DESTINO[ub] != '\0') {
            ++ub;
        }

        if (
            TEXTO_C_CONCATENACION[longConcat] == '\0' && 
            TEXTO_C_DESTINO[ub] == '\0'
        ) {break;}
    }

    if (LONGITUD_DESTINO_BYTE-ub <= longConcat) {
        return ConcatenarTexto_Error_Espacio_Insuficiente;
    }


    while (i < longConcat) {
        TEXTO_C_DESTINO[ub] = TEXTO_C_CONCATENACION[i];
        ++i;
        ++ub;
    }
    TEXTO_C_DESTINO[ub] = '\0';

    return 0;
}
