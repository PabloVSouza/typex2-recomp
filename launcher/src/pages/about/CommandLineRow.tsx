import { useMutation, useQuery, useQueryClient } from "@tanstack/react-query";
import { useTranslation } from "react-i18next";
import { toast } from "sonner";
import { Row } from "@/components/common";
import { Button } from "@/components/ui";
import { api, errorText } from "@/lib";

/** x2-player on the user's PATH, for front ends and cabinets that start built games directly. */
export function CommandLineRow() {
  const { t } = useTranslation();
  const qc = useQueryClient();
  const status = useQuery({ queryKey: ["playerPath"], queryFn: api.playerPath });
  const set = useMutation({
    mutationFn: api.setPlayerPath,
    onError: (e) => toast.error(errorText(e)),
    onSettled: () => qc.invalidateQueries({ queryKey: ["playerPath"] }),
  });
  if (!status.data) return null;
  const added = status.data.added;
  return (
    <Row title={t("about.commandLine")} description={added ? t("about.commandLineAdded") : t("about.commandLineText")}>
      <Button size="sm" variant="outline" disabled={set.isPending} onClick={() => set.mutate(!added)}>
        {added ? t("about.removeFromPath") : t("about.addToPath")}
      </Button>
    </Row>
  );
}
