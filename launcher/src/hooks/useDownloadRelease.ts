import { useMutation } from "@tanstack/react-query";
import { toast } from "sonner";
import { i18n } from "@/i18n";
import { api } from "@/lib";
import type { ReleaseInfo } from "@/lib";

/** This system's file of a release, downloaded by the browser; the release page when the release
 *  has none for this system. */
export function useDownloadRelease() {
  return useMutation({
    mutationFn: (release: ReleaseInfo) => (release.download ? api.downloadRelease(release.tag) : api.openRelease(release.tag)),
    onError: () => toast.error(i18n.t("updates.downloadFailed")),
  });
}
