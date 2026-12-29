#ifndef API_GENERAL_H
    #define API_GENERAL_H "NumCab: 0"

    #include "../DefGeneral.h"
    #include "../Para_Windows/DefErrorAPI.h"
    #include "../Para_Windows/DefInfoAPI.h"

    #define TIPO_8bit   8
    #define TIPO_16bit  16
    #define TIPO_32bit  32
    #ifdef TIPO64_DEFINIDO
        #define TIPO_64bit 64
    #endif

    #define UNIDAD_DE_BYTE      8
    #define UNIDAD_DE_NIBBLE    4
    #define UNIDAD_DE_DIBIT     2
    #define UNIDAD_DE_BIT       1

    #define BANDERA_OP__U32   1
    #define BANDERA_OP__I32   2
    #define BANDERA_OP__FLOAT 3

    // estructuras:
    /*----------------------------------------------------------------------------*/
    
    typedef struct {
        Bool_t _GUARDAR_POSICIONES_DE_INICIO_DE_CADENAS_;
        struct {
            const char *_LISTA_DE_TEXTO_C_;
            size_t  _LONGITUD_DE_LA_LISTA_;
        } Campo_datos_de_entrada;
        struct {
            size_t *_LISTA_DE_SIZEs__GUARDADO_DE_INDICES_;
            size_t  _CANTIDAD_DE_SIZEs_;
        } Campo_datos_de_salida;
    } COMPROBACION_PARAMs;
    
    /*----------------------------------------------------------------------------*/

    typedef struct {
        U32   u32;
        S32   i32;
        float Float;
    } TIPONUM_PARAMs;
    
    // funciones:
    /*----------------------------------------------------------------------------*/

    //=========================================================================
    U16 LeerBit(
        Byte_t BYTE,
        U8 BIT_DE_0_A_7
    );
    //=========================================================================
    Byte_t EscribirBit(
        Byte_t *BYTE,
        U8 BIT_DE_0_A_7,
        Bool_t ESTADO_DE_BIT_EN_1 // "Si" para 1, "No" para 0
    );
    //=========================================================================
    Byte_t SacarDirectorioActual(
        const char  *UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada,
        char  *UBICACION_MODIFICADA_resultado,
        size_t LONGITUD_DEL_BUFFER_DE_RESULTADO,
        Bool_t DEJAR_BARRA_INVERTIDA
    );
    //=========================================================================
    Byte_t LimpiarBuffer(
        Byte_t *BUFFER,
        size_t  LONGITUD_DE_BUFFER
    );
    //=========================================================================
    Byte_t TipoReprDeSignos();
    //=========================================================================
    Byte_t CopiarBuffers(
        void *BUFFER_ORIGEN,
        void *BUFFER_DESTINO,
        size_t LONGITUD_DEL_BUFFER_ORIGEN,
        size_t LONGITUD_DEL_BUFFER_DESTINO,
        Bool_t COMPROBAR_SOLAPAMIENTO_DE_BUFFERS
        // no permite representacion: representacion regida a Byte_t
    );
    //=========================================================================
    Byte_t ComprobarListaDeTexto(
        COMPROBACION_PARAMs* PARAMETROS
    );
    //=========================================================================
    U16 CompararBuffers(
        const void *BUFFER_A,
        const void *BUFFER_B,
        size_t LONGITUD_DEL_BUFFER_A,
        size_t LONGITUD_DEL_BUFFER_B,
        Bool_t LA_LONGITUD_DETERMINA_EL_RESULTADO
        // no permite representacion: representacion regida a Byte_t
    );
    //=========================================================================
    Byte_t InvertirBuffer(
        Byte_t *BUFFER,
        size_t LONGITUD_DE_BUFFER,
        U8 UNIDAD_DE_BYTE_HACIA_BIT // permite byte, nibble, 2bit o bit
    );
    //=========================================================================
    U16 BuscarEnBuffer(
        const void *BUFFER,
        const void *ELEMENTO,
        size_t LONGITUD_DEL_BUFFER,
        size_t LONGITUD_DEL_ELEMENTO,
        size_t POSICION_DE_BUSQUEDA_O_CERO,
        // permite posicionar el comienzo de la busqueda en el buffer
        size_t *UBICACION_RESULTANTE_EN_BYTE
        // no permite representacion: representacion regida a Byte_t
    );
    //=========================================================================
    Byte_t DesplazarBuffer(
        Byte_t *BUFFER,
        size_t LONGITUD_DE_BUFFER,
        size_t CANTIDAD_DE_DESPLAZAMIENTO,
        Bool_t HACIA_LA_IZQUIERDA,      // "Si" para la izquierda, "No" para la derecha
        Bool_t A_UNIDAD_DE_BYTE,        // "Si" para unidad de byte, "No" para unidad de bit
        Bool_t DESPLAZAMIENTO_CIRCULAR  // "Si" para permitirlo, "No" para denegarlo (bruh, obvio)
    );
    //=========================================================================
    Byte_t ConcatenarBuffers(
        void *BUFFER_PRINCIPAL,
        const void *BUFFER_CONCATENAR,
        size_t LONGITUD_DEL_BUFFER_PRINCIPAL,
        size_t LONGITUD_DEL_BUFFER_CONCATENAR,
        size_t INDICE_DE_CONCATENACION,
        // se debe explicitar el comienzo de la concatenacion.
        Bool_t FORZAR_CONCATENACION // "Si" para verificar si hay espacio disponible, "No" para no verificar.
    );
    //=========================================================================
    Byte_t LlenarBuffer(
        void *BUFFER,
        const void *PUNTERO__ELEMENTO,
        size_t  LONGITUD_DEL_BUFFER,
        size_t  LONGITUD_DEL_ELEMENTO,
        // no permite representacion: representacion regida a Byte_t
        Bool_t FORZAR_LLENADO // "Si" para permitir que el último elemento no se copie bien, "No" para verificar si caben exactos.
    );
    //=========================================================================
    Byte_t IntercambiarBuffers(
        void *BUFFER_DESTINO,
        void *BUFFER_B,
        size_t LONGITUD_DEL_BUFFER_DESTINO,
        size_t LONGITUD_DEL_BUFFER_B
        // no permite representacion: representacion regida a Byte_t
    );
    //=========================================================================
    // TODO: Apartir de aquí, estas funciones no tienen implementaciones.
    Byte_t TextoNumeroConversion(
        TIPONUM_PARAMs NUMERO,
        char *TEXTO_C,
        U8 BANDERA_OP
    );
    //=========================================================================
    size_t LongitudDeTexto(
        const char *TEXTO_C
    );
    //=========================================================================
    Byte_t TextoMinusMayusConversion(
        char *TEXTO_C,
        Bool_t CONVERSION_A_MAYUSCULAS // "Si" para mayúsculas, "No" para mínusculas
    );
    //=========================================================================
    Byte_t ConcatenarTexto(
        char *TEXTO_C_DESTINO,
        const char *TEXTO_C_CONCATENACION,
        size_t LONGITUD_DESTINO_BYTE
    );
    //=========================================================================


#endif
