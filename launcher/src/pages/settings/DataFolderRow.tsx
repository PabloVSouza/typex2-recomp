import { useState } from "react";
import { useMutation } from "@tanstack/react-query";
import { useTranslation } from "react-i18next";
import { toast } from "sonner";
import { Row } from "@/components/common";
import {
  AlertDialog,
  AlertDialogAction,
  AlertDialogCancel,
  AlertDialogContent,
  AlertDialogDescription,
  AlertDialogFooter,
  AlertDialogHeader,
  AlertDialogTitle,
  Button,
} from "@/components/ui";
import { api, errorText, pickFolder, type AppStateData } from "@/lib";

/** The launcher's data folder (settings, builds, tools), which the user can move: to a
 * folder that survives reinstalling the OS, or next to the games. */
export function DataFolderRow({ data }: { data: AppStateData }) {
  const { t } = useTranslation();
  // undefined: no dialog; null: back to the default folder
  const [target, setTarget] = useState<string | null | undefined>(undefined);
  const move = useMutation({
    mutationFn: (path: string | null) => api.setDataFolder(path),
    onError: (e) => toast.error(errorText(e)),
  });
  const fixed = data.data_kind === "portable" || data.data_kind === "env";
  const path = <span className="break-all font-mono">{data.data}</span>;
  const description = fixed ? (
    <>
      {path}
      <br />
      {data.data_kind === "portable" ? t("about.dataPortable") : t("about.dataEnv")}
    </>
  ) : (
    path
  );
  const choose = async () => {
    const dir = await pickFolder(t("about.dataPick"));
    if (dir) setTarget(dir);
  };
  return (
    <Row title={t("about.data")} description={description}>
      {data.os !== "android" && !fixed && (
        <div className="flex gap-2">
          {data.data_kind === "chosen" && (
            <Button size="sm" variant="ghost" disabled={move.isPending} onClick={() => setTarget(null)}>
              {t("about.dataDefault")}
            </Button>
          )}
          <Button size="sm" variant="outline" disabled={move.isPending} onClick={choose}>
            {move.isPending ? t("about.dataMoving") : t("about.dataChange")}
          </Button>
        </div>
      )}
      <AlertDialog open={target !== undefined} onOpenChange={(open) => !open && setTarget(undefined)}>
        <AlertDialogContent>
          <AlertDialogHeader>
            <AlertDialogTitle>{t("about.dataMoveTitle")}</AlertDialogTitle>
            <AlertDialogDescription>
              {target === null ? t("about.dataMoveDefault") : t("about.dataMoveText", { path: target })}
            </AlertDialogDescription>
          </AlertDialogHeader>
          <AlertDialogFooter>
            <AlertDialogCancel>{t("common.cancel")}</AlertDialogCancel>
            <AlertDialogAction
              onClick={() => {
                if (target !== undefined) move.mutate(target);
                setTarget(undefined);
              }}
            >
              {t("about.dataMove")}
            </AlertDialogAction>
          </AlertDialogFooter>
        </AlertDialogContent>
      </AlertDialog>
    </Row>
  );
}
