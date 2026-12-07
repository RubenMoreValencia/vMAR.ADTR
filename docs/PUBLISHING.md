# Publication / publicación del repositorio

**Distribución fuente vMAR.ADTR 1.0.0.** Native kernel and CMake package 0.3.0, native shared compatibility major 0, FFI ABI 1.0. Python package 1.0.0 (pure Python consumer; native binaries built separately). No remote repository, tag, GitHub release, PyPI or CRAN publication is performed by this folder. The repository owner performs the publication after reviewing the update.

## Preparar la actualización

1. Conservar una copia de la carpeta HF1 y comprobar que no existen cambios locales sin respaldar en el repositorio actual (`git status --short`). Descomprimir esta distribución en una carpeta separada y verificar `python3 scripts/verify_release.py` desde la raíz.
2. Validar la instalación desde fuentes limpias (README, `scripts/validate_release.py`), con un nuevo run_id. La publicación no requiere repetir fases de diseño matemático. Los dos controles Python ML/RL pueden omitirse por dependencias ausentes; no se declara que se hayan ejecutado. La interfaz R es base R, no un paquete CRAN.
3. Copiar el contenido a su repositorio `vMAR.ADTR` conservando `.git` y respaldando primero todo cambio local. Evitar borrar ramas, configuración, evidencias locales o historial. Por ejemplo `rsync -av --exclude=.git /ruta/distribucion/vMAR.ADTR/ /ruta/repositorio/vMAR.ADTR/` (sin `--delete`). Verificar el manifiesto final de nuevo. Revisar archivos antiguos no incluidos; no eliminarlos automáticamente.
4. Revisar los archivos congelados de `evidencia/` y sus metadatos antes de publicar. Algunos registros históricos contienen rutas absolutas de desarrollo, versión del SO y herramientas. Se han conservado para no alterar evidencia. `PUBLICATION_REVIEW.txt` enumera rutas de archivos a revisar; no certifica ausencia de información privada. Si decide excluir o redactar alguno, conserve la distribución original privada y regenere explícitamente el manifiesto público; no presente la versión redactada como idéntica a la original. `.gitignore` permite los archivos congelados del ZIP e ignora nuevas ejecuciones, cachés y compilaciones; no elimina archivos que Git ya siga.
5. Examinar el diff y el listado a publicar; conservar `LICENSE`, `CITATION.cff`, `VERSION`, `RELEASE.json`, `docs/`, `include/`, `src/`, `python/`, `interfaces/`, `scripts/`, `reference/`, pruebas, ejemplos, fuentes reproducibles y evidencias requeridas. No incorporar binarios, entornos virtuales o secretos. Confirmar la rama/remote reales, no sobreescribir trabajo de terceros.

```sh
git status --short
git remote -v
git diff --stat
git add -A
git diff --cached --stat
git diff --cached --name-only
# Solo tras revisar el contenido:
git commit -m "Release vMAR.ADTR 1.0.0 (F10-Final)"
git push origin HEAD
# Si aún no existe la etiqueta y se ha aprobado el commit:
git tag -a v1.0.0 -m "vMAR.ADTR 1.0.0 — F10-Final"
git push origin v1.0.0
```

No usar `--force`. Compruebe que la etiqueta no existe antes de crearla. Crear el GitHub Release de la etiqueta `v1.0.0` desde la interfaz de GitHub, incluyendo la distribución y su SHA-256 si se decide publicar esos archivos. Cita académica: `CITATION.cff` no anticipa DOI ni fecha de publicación; la fecha efectiva solo debe registrarse después de decidir/publicar, actualizando el manifiesto si cambia el archivo. La CI incluida es una propuesta de validación remota; su ejecución real deberá comprobarse en GitHub.

Suggested description: MIT-licensed C23 scientific infrastructure for identifying, observing, preserving, relating and interpreting heterogeneous knowledge, with Python and R consumers and independent mathematical references. Native Image integration is an explicitly open extension, not a claim of this release.
