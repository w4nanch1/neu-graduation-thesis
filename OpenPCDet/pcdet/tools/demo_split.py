import argparse
import glob
from pathlib import Path

try:
    import open3d
    from visual_utils import open3d_vis_utils as V
    OPEN3D_FLAG = True
except:
    import mayavi.mlab as mlab
    from visual_utils import visualize_utils as V
    OPEN3D_FLAG = False

import numpy as np
import torch

from pcdet.config import cfg, cfg_from_yaml_file
from pcdet.datasets import DatasetTemplate
from pcdet.models import build_network, load_data_to_gpu
from pcdet.utils import common_utils
# from eval_utils import coalEval

class DemoDataset(DatasetTemplate):
    def __init__(self, dataset_cfg, class_names, training=True, root_path=None, logger=None, ext='.txt'):
        super().__init__(
        dataset_cfg=dataset_cfg, class_names=class_names, training=training, root_path=root_path, logger=logger
        )
        self.root_path = root_path
        self.ext = ext
        data_file_list = glob.glob(str(root_path / f'*{self.ext}')) \
            if self.root_path.is_dir() else [self.root_path]
        data_file_list.sort()
        self.sample_file_list = data_file_list

    def __len__(self):
        return len(self.sample_file_list)

    def __getitem__(self, index):
        if self.ext == '.txt':
            points = np.loadtxt(self.sample_file_list[index], dtype=np.float32).reshape(-1, 3)
        else:
            raise NotImplementedError

        input_dict = {
            'points': points,
            'frame_id': index,
        }

        data_dict = self.prepare_data(data_dict=input_dict)
        return data_dict
    
def parse_config(config):
    parser = argparse.ArgumentParser(description='arg parser')
    parser.add_argument('--cfg_file', type=str, default=None,
                    help='specify the config for demo')
    parser.add_argument('--data_path', type=str, default='demo_data',
                    help='specify the point cloud data file or directory')
    parser.add_argument('--ckpt', type=str, default='checkpoint_epoch_300.pth', \
                        required=True, help='specify the pretrained model')
    parser.add_argument('--ext', type=str, default='.txt', \
                        help='specify the extension of your point cloud data file')
    args = parser.parse_args()

    cfg_from_yaml_file(config, cfg)
    return args, cfg

def main():
    config_coal = './cfgs/coal_models/pointpillar_coal.yaml'
    config_support = './cfgs/coal_models/pointpillar_support.yaml'
    args_c, cfg_c = parse_config(config_coal)
    args_s, cfg_s = parse_config(config_support)
    logger = common_utils.create_logger()
    logger.info('-----------------Quick Demo of OpenPCDet-------------------------')
    demo_dataset_c = DemoDataset(
        dataset_cfg=cfg_c.DATA_CONFIG, class_names=cfg_c.CLASS_NAMES, training=False,
        root_path=Path('../data/coal_coal/testing/points/'),  logger=logger)
    demo_dataset_s = DemoDataset(
        dataset_cfg=cfg_s.DATA_CONFIG, class_names=cfg_s.CLASS_NAMES, training=False,
        root_path=Path('../data/coal_coal/testing/points/'),  logger=logger)
    logger.info(f'Total number of samples: \t{len(demo_dataset_c)}')

    ## load model
    model_c = build_network(model_cfg=cfg_c.MODEL, num_class=len(cfg_c.CLASS_NAMES), \
                            dataset=demo_dataset_c)
    model_c.load_params_from_file(filename=\
                                '../output/cfgs/coal_models/pointpillar_coal/coal/ckpt/'\
                                    +args_c.ckpt, logger=logger, to_cpu=True)
    model_c.cuda()
    model_c.eval()

    model_s = build_network(model_cfg=cfg_s.MODEL, num_class=len(cfg_s.CLASS_NAMES), \
                            dataset=demo_dataset_s)
    model_s.load_params_from_file(filename=\
                                '../output/cfgs/coal_models/pointpillar_support/support/ckpt/'\
                                    +args_s.ckpt, logger=logger, to_cpu=True)
    model_s.cuda()
    model_s.eval()

    with torch.no_grad():
        for idx, (data_dict_c, data_dict_s) in enumerate(zip(demo_dataset_c, demo_dataset_s)):
            logger.info(f'Visualized sample index: \t{idx + 1}')
            data_dict_c = demo_dataset_c.collate_batch([data_dict_c])
            data_dict_s = demo_dataset_s.collate_batch([data_dict_s])

            load_data_to_gpu(data_dict_c)
            load_data_to_gpu(data_dict_s)

            pred_dicts_c, _ = model_c.forward(data_dict_c)
            pred_dicts_s, _ = model_s.forward(data_dict_s)

            print(pred_dicts_c)
            print(pred_dicts_s)
            V.draw_scenes(
                points=data_dict_c['points'][:, 1:], 
                ref_boxes=torch.cat((pred_dicts_c[0]['pred_boxes'],pred_dicts_s[0]['pred_boxes']), dim=0),
                ref_scores=torch.cat((pred_dicts_c[0]['pred_scores'],pred_dicts_s[0]['pred_scores']), dim=0), 
                ref_labels=torch.tensor([1] * len(pred_dicts_c[0]['pred_labels'])+\
                                        [2]*len(pred_dicts_s[0]['pred_labels']))
            )

            # V.draw_scenes(
            #     points=data_dict_c['points'][:, 1:], ref_boxes=pred_dicts_c[0]['pred_boxes'],
            #     ref_scores=pred_dicts_c[0]['pred_scores'], ref_labels=pred_dicts_c[0]['pred_labels']
            # )
            # V.draw_scenes(
            #     points=data_dict_s['points'][:, 1:], ref_boxes=pred_dicts_s[0]['pred_boxes'],
            #     ref_scores=pred_dicts_s[0]['pred_scores'], ref_labels=pred_dicts_s[0]['pred_labels']
            # )

            if not OPEN3D_FLAG:
                mlab.show(stop=True)
    logger.info('Demo done.')

if __name__ == '__main__':
    main()